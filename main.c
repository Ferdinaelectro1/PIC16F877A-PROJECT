#include <pic16f877a.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_TACHES 10

#define ETAGE_STEP 1000

#define INTERVALLE 400 

#define PANIC_INTERVALLE 100 //panic system

#define WAIT_FOR_PERSONNE_OUT 2000

//Pas d'initialisation ,  imposé par SDCC
volatile unsigned long millis_count;
unsigned char oldPortState ;
unsigned char currentEtage ;
unsigned char taches[MAX_TACHES];
unsigned char tache_position;
unsigned char current_execute_tache;
bool motor_running ;
bool no_tache_running ;
unsigned long old_millis_count;
unsigned char etage_to_go;
unsigned char etage;
unsigned char betweenEtages;
bool wait_personne_out;
volatile bool system_panic;

static const unsigned char segdigits[5] = {
    0x7D, // G -> 0b01111101
    0x06, // 1 -> 0b00000110
    0x5B, // 2 -> 0b01011011
    0x4F, // 3 -> 0b01001111
    0x73  // P -> 0b01110011
};

//Fonction de panic
void printPanic()
{
    if(PORTD & (0x04))
        PORTB = segdigits[0x04];
    else 
        PORTB = 0x00;
}

// Fonction de délai manuelle (~1 ms à 4 MHz)
void delay_ms(unsigned int ms) {
    unsigned int i;
    volatile unsigned int j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 333; j++);  // ajustable selon fréquence
}

void print7seg(unsigned char nbr)
{
    if (nbr > 3)
        return;
    PORTB = segdigits[nbr];
}

void motorGoTo(unsigned char etage)
{
    if(currentEtage < etage) //si l'etage à aller est en haut 
    {
        unsigned char i;
        for(i = currentEtage; i <= etage ; i++)
        {
            PORTD = 0x01;//monter le moteur
            delay_ms(ETAGE_STEP);//pause de montage
            print7seg(i); //afficher l'etage atteint
        }
    }
    else if(currentEtage > etage) //si l'etage à aller est en bas
    {
        unsigned char i;
        for(i = currentEtage; i >= etage; --i)
        {
            PORTD = 0x02;//descendre le moteur
            delay_ms(ETAGE_STEP);//pause de descente
            print7seg(i); //afficher l'etage atteint
            if(i == 0x00)
                break;//quitter la boucle sinon la décrémentation va donner un i > 0;
        }
    }
    PORTD = 0x00; //couper les moteurs
    currentEtage = etage;//etage actuel
}

void onCliquecallBack(unsigned char bitPos)
{

    if(tache_position >= MAX_TACHES)//si le nombre max de tache est atteint
    {
        return;
    }
    switch (bitPos)
    {
    case 0x00: //bit 0
        //motorGoTo(0x03);
        taches[tache_position] = 0x03;
        //print7seg(0x03);
        break;
    case 0x01: //bit 1
        //motorGoTo(0x02);
        taches[tache_position] = 0x02;
        //print7seg(0x02);
        break;
    case 0x02: //bit 2
        //motorGoTo(0x01);
        taches[tache_position] = 0x01;
        //print7seg(0x01);
        break;
    case 0x03: //bit 3
        //motorGoTo(0x00);
        taches[tache_position] = 0x00;
        //print7seg(0x00);
        break;
    default:  //autre bit
        break;
    }
    tache_position += 1;
}

void motorUp()
{
    if(motor_running)
    {
        PORTD |= 0x01; //monter le moteur
        PORTD &= ~(0x02); //couper le moteur de descente
    }
}

void motorDown()
{
    if(motor_running)
    {
        PORTD |= 0x02; //descendre le moteur
        PORTD &= ~(0x01); //couper le moteur de montée
    }
}

void stopMotor()
{
    PORTD &= ~(0x03); //couper les moteurs 
}

void motorHandle()
{
    if(current_execute_tache >= tache_position)
    {
        stopMotor();
        old_millis_count = millis_count;
        //current_execute_tache = 0x00;
        //tache_position = 0x00;
        //etage_to_go = 0x00;
        //aucune tache à exécuter
        etage_to_go = currentEtage;
        PORTD |= 0x08;
        PORTD |= 0x04;
        wait_personne_out = false;
        return;
    }
    
    //Si le flag d'évacuation est actif attendre d'abord
    if(wait_personne_out)
    {
        PORTD |= 0x08;
        PORTD &= ~(0x04);
        if(millis_count - old_millis_count >= WAIT_FOR_PERSONNE_OUT)
        {
            old_millis_count = millis_count;
            wait_personne_out = false;
        }
        return;
    }

    etage = taches[current_execute_tache];
    betweenEtages = (currentEtage > etage) ? (currentEtage - etage) : (etage - currentEtage); 
    if(betweenEtages == 0)//même étage , donc quitter 
    {  
        current_execute_tache += 1;
        motor_running = false;
        stopMotor();
        return;
    }

    if(betweenEtages)//si c'est un déplacement vers un autre étage
    {
        PORTD |= 0x04; //allumer une led
        PORTD &= ~(0X08);//eteindre la seconde led
        if(currentEtage < etage) //si l'etage à aller est en haut 
        {
            if(millis_count - old_millis_count >= ETAGE_STEP)
            {
                etage_to_go += 1;
                //Si on a finit un premier client , on passe au client suivant
                if(etage_to_go >= etage)
                {
                    current_execute_tache += 1;
                    //etage_to_go = etage; //juste pour afficher l'étage final
                    currentEtage = etage;
                    //etage_to_go = currentEtage;
                    print7seg(etage_to_go);
                    betweenEtages = 0x00;
                    wait_personne_out = true;//patienter que tout le monde sort de l'ascenseur
                }
                else
                {
                    print7seg(etage_to_go);
                }
                old_millis_count = millis_count;
                stopMotor();
            }
            else
            {
                motor_running = true;
                motorUp();
            }
        }
        else if(currentEtage > etage) //si l'etage à aller est en bas
        {
            if(millis_count - old_millis_count >= ETAGE_STEP )
            {
                etage_to_go -= 1;
                //Si on a finit un premier client , on passe au client suivant
                if(etage_to_go <= etage)
                {
                    current_execute_tache += 1;
                    //etage_to_go = etage;
                    currentEtage = etage;
                    print7seg(etage_to_go);
                    //etage_to_go = 0x00;
                    betweenEtages = 0x00;
                    wait_personne_out = true;
                }
                else
                {
                    print7seg(etage_to_go);
                }
                old_millis_count = millis_count;
                stopMotor();
            }
            else
            {
                motor_running = true;
                motorDown();
            }
        }
    }
}

int main(void)
{
    unsigned long oldTime;
    unsigned char i;
    unsigned char modBits;
    //Initialisation des variables global , imposé par le compilateur SDCC
    millis_count = 0;
    oldPortState = 0x00;
    currentEtage = 0x00;
    tache_position = 0;
    current_execute_tache = 0;
    motor_running = false;
    no_tache_running = true;
    wait_personne_out = false;
    old_millis_count = 0;
    etage_to_go = 0x00;
    system_panic = false;

    //mettre le portB en sortie pour les afficheurs 7seg
    TRISB = 0x00;
    //mettre le portD en sortie pour les moteurs, les leds et init des moteurs
    TRISD = 0x00;
    PORTD = 0x00;

    //mettre les 4 premier bits du port C en entrée pour les bouttons et le switch
    TRISC |= 0x1F;
    
    //initialisation des 7seg
    print7seg(0x00);//afficher G

    oldTime = millis_count;
    while (1)
    {
        if(system_panic)//systeme en panic
        {
            if(millis_count - oldTime >= PANIC_INTERVALLE)
            {
                PORTD ^= (0x08);
                PORTD ^= (0x04);
                printPanic();
                oldTime = millis_count;
            }
        }
        else
        {
            if(PORTC & (0x10))//verifier l'état du systeme
            {
                PORTD = 0x00;//couper le systeme
                system_panic = true;
            } 
            else {    
                if(PORTC != oldPortState)
                {
                    //faire un ou-exlusif pour détecter les bits du port 
                    //qui on changé d'état
                    modBits = PORTC ^ oldPortState; 
                    i = 0;
                    for(i = 0; i < 8; i++)
                    {
                        if(modBits & (1 << i)) //si le bit i a été modifié
                        {
                            //si le bit i modifié est à 1 sur le portC,
                            // alors ceci dit c'est un front montant 
                            if(PORTC & (1 << i)) 
                            {
                                //le bit n°i du portC a détecté un clic
                                onCliquecallBack(i);
                                //PORTD ^= 0x08; //toggle une autre led pour indiquer un clic
                            }
                        }
                    }
                    oldPortState = PORTC; //mémoriser la nouvelle valeur du portC
                }
                motorHandle();
            }
        }
        millis_count += 1;
        delay_ms(1);
    }
}
#include <pic16f877a.h>
#include <stdint.h>

#define MAX_TACHES 4
#define ETAGE_STEP 500

volatile unsigned long millis_count = 0;
unsigned char oldPortState = 0x00;
unsigned char currentEtage = 0x00;
unsigned char taches[MAX_TACHES];
unsigned char tache_position = 0;

static const unsigned char segdigits[4] = {
    0x7D, // 0 -> 0b01111101
    0x06, // 1 -> 0b00000110
    0x5B, // 2 -> 0b01011011
    0x4F  // 3 -> 0b01001111
};

//fonction millis
unsigned long millis()
{
    return millis_count;
}


// Fonction de délai manuelle (~1 ms à 4 MHz)
void delay_ms(unsigned int ms) {
    unsigned int i, j;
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

void onCliqueHandle(unsigned char bitPos)
{
    if(tache_position >= MAX_TACHES)
    {
        return;
    }
    switch (bitPos)
    {
    case 0x00: //bit 0
        motorGoTo(0x03);
        taches[tache_position] = 0x03;
        //print7seg(0x03);
        break;
    case 0x01: //bit 1
        motorGoTo(0x02);
        taches[tache_position] = 0x02;
        //print7seg(0x02);
        break;
    case 0x02: //bit 2
        motorGoTo(0x01);
        taches[tache_position] = 0x01;
        //print7seg(0x01);
        break;
    case 0x03: //bit 3
        motorGoTo(0x00);
        taches[tache_position] = 0x00;
        //print7seg(0x00);
        break;
    default:  //autre bit
        break;
    }
    tache_position += 1;
}

int main(void)
{
    unsigned char i = 0;
    //mettre le portB en sortie pour les afficheurs 7seg
    TRISB = 0x00;
    //mettre le portD en sortie pour les moteurs et init des moteurs
    TRISD = 0x00;
    PORTD = 0x00;
    //mettre les 4 premier bits du port C en entrée pour les bouttons
    TRISC |= 0x0F;
    
    //initialisation des 7seg
    print7seg(0x00);//afficher G

    while (1)
    {
        if(PORTC != oldPortState)
        {
            //faire un ou-exlusif pour détecter les bits du port 
            //qui on changé d'état
            unsigned char modBits = PORTC ^ oldPortState; 
            unsigned char i = 0;
            for(i = 0; i < 8; i++)
            {
                if(modBits & (1 << i)) //si le bit i a été modifié
                {
                    //si le bit i modifié est à 1 sur le portC,
                    // alors ceci dit c'est un front montant 
                    if(PORTC & (1 << i)) 
                    {
                        //le bit n°i du portC a détecté un clic
                        onCliqueHandle(i);
                    }
                }
            }
            oldPortState = PORTC; //mémoriser la nouvelle valeur du portC
        }
        delay_ms(50);
    }
}
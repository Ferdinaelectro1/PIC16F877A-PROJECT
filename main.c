#include <pic16f877a.h>
#include <stdint.h>

unsigned char oldPortState = 0x00;

static const unsigned char segdigits[4] = {
    0x7D, // 0 -> 0b01111101
    0x06, // 1 -> 0b00000110
    0x5B, // 2 -> 0b01011011
    0x4F  // 3 -> 0b01001111
};


void print7seg(unsigned char nbr)
{
    if (nbr > 3)
        return;
    PORTB = segdigits[nbr];
}


// Fonction de délai manuelle (~1 ms à 4 MHz)
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 333; j++);  // ajustable selon fréquence
}


void onCliqueHandle(unsigned char bitPos)
{
    switch (bitPos)
    {
    case 0x00: //bit 0
        print7seg(0x03);
        break;
    case 0x01: //bit 1
        print7seg(0x02);
        break;
    case 0x02: //bit 2
        print7seg(0x01);
        break;
    case 0x03: //bit 3
        print7seg(0x00);
        break;
    default:  //autre bit
        print7seg(0x00);
        break;
    }
}

int main(void)
{
    unsigned char i = 0;
    //mettre le portB en sortie
    TRISB = 0X00;
    //mettre les 4 premier bits du port C en entrée
    TRISC |= 0x0F;
    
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
#include <pic16f877a.h>
#include <stdint.h>

unsigned char oldPortState = 0x00;

static const unsigned char segdigits[10] = {
    0x3F, // 0 -> 0b00111111
    0x09, // 1 -> 0b00001001
    0x5E, // 2 -> 0b01011110
    0x5B, // 3 -> 0b01011011
    0x6C, // 4 -> 0b01101100
    0x73, // 5 -> 0b01110011
    0x77, // 6 -> 0b01110111
    0x19, // 7 -> 0b00011001
    0xFF, // 8 -> 0b11111111
    0x7B  // 9 -> 0b01111011
};

static const unsigned char segdigits2[4] = {
    0x7D, // 0 -> 0b01111101
    0x06, // 1 -> 0b00000110
    0x5B, // 2 -> 0b01011011
    0x4F  // 3 -> 0b01001111
};


void print7seg(unsigned char nbr)
{
    if (nbr > 3)
        return;
    PORTB = segdigits2[nbr];
}


// Fonction de délai manuelle (~1 ms à 4 MHz)
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 333; j++);  // ajustable selon fréquence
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
        if (PORTC & 0x01)   // Si RC0 est à 1
        {
            print7seg(0x03);
            delay_ms(50);
        }
        else if(PORTC & 0x02)   // Si RC1 est à 1
        {
            print7seg(0x02);
            delay_ms(50);
        }
        else if(PORTC & 0x04)   // Si RC2 est à 1
        {
            print7seg(0x01);
            delay_ms(50);
        }
        else if(PORTC & 0x08)   // Si RC3 est à 1
        {
            print7seg(0x00);
            delay_ms(50);
        }
        else
        {
            print7seg(0x00);
            delay_ms(50);
        }

    }
}
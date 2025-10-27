#include <pic16f84a.h>

void delay_ms(unsigned int ms) {
    unsigned int i;
    volatile unsigned int j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 333; j++);  // ajustable selon fréquence
}

void main() {
    TRISB = 0x00;  // PORTB en sortie
    PORTB = 0xFF; // Allumer toutes les LED
    
    while(1) {
        PORTB = 0x00;  // Éteindre toutes les LED
        delay_ms(500);
        PORTB = 0xFF;  // Allumer toutes les LED
        delay_ms(500);
    }
}
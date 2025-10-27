#include <pic16f877a.h>

// CONFIGURATION FUSES POUR SDCC
__code unsigned int __at 0x2007 __config = (
    _HS_OSC &        // High Speed Crystal (16MHz)
    _WDT_OFF &       // Watchdog Timer OFF
    _PWRTE_ON &      // Power-up Timer ON
    _BOREN_ON &      // Brown-out Reset ON
    _LVP_OFF         // Low Voltage Programming OFF
);

int main(void)
{
    TRISB = 0x00;    // PORT B en sortie
    PORTB = 0xFF;    // Allume toutes les LED
    
    while(1)
    {
        // Boucle infinie - LED restent allumées
    }
}
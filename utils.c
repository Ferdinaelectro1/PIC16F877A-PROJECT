#include <stdint.h>
#include "utils.h"
#include <pic16f877a.h>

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

void print7seg(unsigned char nbr)
{
    if (nbr > 9)
        return;
    PORTB = segdigits[nbr];
}
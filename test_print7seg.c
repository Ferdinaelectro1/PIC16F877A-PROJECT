#include <stdio.h>
#include <stdint.h>

#define HOST_BUILD
#include "utils.h"

extern uint8_t print7seg(uint8_t nbr);

int main(void)
{
    for (uint8_t i = 0; i < 10; ++i) {
        uint8_t m = print7seg(i);
        printf("%u -> 0x%02X\n", i, m);
    }
    return 0;
}

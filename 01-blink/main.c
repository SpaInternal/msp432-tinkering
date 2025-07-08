#include "msp.h"

// simple delay
void delay(volatile uint32_t count) {
    while (count--);
}

void main(void) {
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD; // stop watchdog

    P1->DIR |= BIT0;   // P1.0 output (red LED)
    P1->OUT &= ~BIT0;  // start off

    while (1) {
        P1->OUT ^= BIT0;   // toggle
        delay(200000);
    }
}

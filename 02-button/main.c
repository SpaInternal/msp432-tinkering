#include "msp.h"

void delay(volatile uint32_t count) {
    while (count--);
}

void main(void) {
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;

    // red LED on P1.0
    P1->DIR |= BIT0;
    P1->OUT &= ~BIT0;

    // button on P1.1 - need to enable pull-up resistor
    P1->DIR &= ~BIT1;   // input
    P1->REN |= BIT1;    // enable resistor
    P1->OUT |= BIT1;    // pull-up (not pull-down)

    while (1) {
        if (!(P1->IN & BIT1)) {         // button pressed (goes low)
            delay(20000);               // debounce
            P1->OUT ^= BIT0;           // toggle LED
            while (!(P1->IN & BIT1));   // wait for release
            delay(20000);
        }
    }
}

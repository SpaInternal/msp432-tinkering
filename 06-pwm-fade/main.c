#include "msp.h"

void main(void) {
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;

    // RGB LED red channel on P2.0
    P2->DIR |= BIT0;
    P2->OUT &= ~BIT0;

    uint32_t period = 1000;
    int32_t duty = 0;
    int32_t step = 1;
    volatile uint32_t i;

    // software PWM - manually toggle the pin
    // not using timer PWM yet, just doing it in a loop
    while (1) {
        if (duty > 0) {
            P2->OUT |= BIT0;
            for (i = 0; i < duty; i++);
        }
        if (duty < period) {
            P2->OUT &= ~BIT0;
            for (i = 0; i < (period - duty); i++);
        }

        duty += step;
        if (duty >= (int32_t)period || duty <= 0)
            step = -step;
    }
}

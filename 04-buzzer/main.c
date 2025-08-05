#include "msp.h"

void delay(volatile uint32_t count) {
    while (count--);
}

// toggle a pin at a frequency to make sound
void play_tone(uint32_t half_period, uint32_t duration) {
    uint32_t cycles = duration / (half_period * 2);
    uint32_t i;
    for (i = 0; i < cycles; i++) {
        P2->OUT |= BIT4;
        delay(half_period);
        P2->OUT &= ~BIT4;
        delay(half_period);
    }
}

void main(void) {
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;

    P2->DIR |= BIT4;   // buzzer pin
    P2->OUT &= ~BIT4;

    // half-period values I figured out by trial and error
    // lower number = higher pitch
    while (1) {
        play_tone(570, 500000);     // C
        delay(50000);

        play_tone(508, 500000);     // D
        delay(50000);

        play_tone(453, 500000);     // E
        delay(50000);

        play_tone(427, 500000);     // F
        delay(50000);

        play_tone(380, 500000);     // G
        delay(200000);
    }
}

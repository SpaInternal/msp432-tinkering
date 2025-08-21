#include "msp.h"

void uart_init(void) {
    P1->SEL0 |= BIT2 | BIT3;
    P1->SEL1 &= ~(BIT2 | BIT3);
    EUSCI_A0->CTLW0 |= UCSWRST;
    EUSCI_A0->CTLW0 |= UCSSEL__SMCLK;
    EUSCI_A0->BRW = 26;
    EUSCI_A0->CTLW0 &= ~UCSWRST;
}

void uart_tx(char c) {
    while (!(EUSCI_A0->IFG & UCTXIFG));
    EUSCI_A0->TXBUF = c;
}

void uart_print(char *str) {
    while (*str) uart_tx(*str++);
}

void uart_print_num(uint32_t n) {
    char buf[12];
    int i = 0;
    if (n == 0) { uart_tx('0'); return; }
    while (n > 0) {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }
    while (i > 0) uart_tx(buf[--i]);
}

void delay(volatile uint32_t count) {
    while (count--);
}

void main(void) {
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;
    uart_init();

    // set up ADC on P5.5 (A0)
    P5->SEL0 |= BIT5;
    P5->SEL1 |= BIT5;

    ADC14->CTL0 = ADC14_CTL0_SHT0_5 | ADC14_CTL0_ON | ADC14_CTL0_SHP;
    ADC14->CTL1 = ADC14_CTL1_RES__14BIT;
    ADC14->MCTL[0] = ADC14_MCTLN_INCH_0;
    ADC14->CTL0 |= ADC14_CTL0_ENC;

    uart_print("reading ADC...\r\n");

    while (1) {
        ADC14->CTL0 |= ADC14_CTL0_SC;                      // start
        while (!(ADC14->IFGR0 & ADC14_IFGR0_IFG0));        // wait

        uint32_t raw = ADC14->MEM[0];
        uint32_t mv = (raw * 3300) / 16384;     // 3.3V ref, 14 bit

        uart_print("raw=");
        uart_print_num(raw);
        uart_print("  ");
        uart_print_num(mv);
        uart_print(" mV\r\n");

        delay(500000);
    }
}

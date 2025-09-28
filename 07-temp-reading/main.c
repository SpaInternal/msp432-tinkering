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

void uart_print_num(int32_t n) {
    char buf[12];
    int i = 0;
    if (n < 0) { uart_tx('-'); n = -n; }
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

    // turn on 2.5V reference for temp sensor
    REF_A->CTL0 = REF_A_CTL0_VSEL_3 | REF_A_CTL0_ON;
    delay(1000);

    // ADC channel 22 = on-chip temp sensor
    ADC14->CTL0 = ADC14_CTL0_SHT0_5 | ADC14_CTL0_ON | ADC14_CTL0_SHP;
    ADC14->CTL1 = ADC14_CTL1_RES__14BIT | ADC14_CTL1_TCMAP;
    ADC14->MCTL[0] = ADC14_MCTLN_INCH_22 | ADC14_MCTLN_VRSEL_1;
    ADC14->CTL0 |= ADC14_CTL0_ENC;

    // calibration values stored in chip - found these addresses in the datasheet
    float cal30 = *(uint32_t *)0x201F0;
    float cal85 = *(uint32_t *)0x201F4;

    uart_print("temp sensor\r\n");

    while (1) {
        ADC14->CTL0 |= ADC14_CTL0_SC;
        while (!(ADC14->IFGR0 & ADC14_IFGR0_IFG0));

        uint32_t raw = ADC14->MEM[0];
        float tempC = 30.0 + ((float)raw - cal30) * 55.0 / (cal85 - cal30);
        int32_t c = (int32_t)tempC;
        int32_t f = c * 9 / 5 + 32;

        uart_print_num(c);
        uart_print(" C / ");
        uart_print_num(f);
        uart_print(" F\r\n");

        delay(1000000);
    }
}

#include "msp.h"

void uart_init(void) {
    // P1.2 = RX, P1.3 = TX
    P1->SEL0 |= BIT2 | BIT3;
    P1->SEL1 &= ~(BIT2 | BIT3);

    EUSCI_A0->CTLW0 |= UCSWRST;          // reset
    EUSCI_A0->CTLW0 |= UCSSEL__SMCLK;    // SMCLK clock source
    EUSCI_A0->BRW = 26;                   // 3MHz / 115200
    EUSCI_A0->CTLW0 &= ~UCSWRST;         // release
}

void uart_tx(char c) {
    while (!(EUSCI_A0->IFG & UCTXIFG));
    EUSCI_A0->TXBUF = c;
}

void uart_print(char *str) {
    while (*str) {
        uart_tx(*str);
        str++;
    }
}

char uart_rx(void) {
    while (!(EUSCI_A0->IFG & UCRXIFG));
    return EUSCI_A0->RXBUF;
}

void main(void) {
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;

    uart_init();

    uart_print("UART echo test\r\n");
    uart_print("type something:\r\n");

    while (1) {
        char c = uart_rx();
        uart_tx(c);            // echo it back

        if (c == '\r')
            uart_tx('\n');
    }
}

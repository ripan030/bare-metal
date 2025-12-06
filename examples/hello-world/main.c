#define UART0_DR   ((volatile unsigned int*)0x10009000)
#define UART0_FR   ((volatile unsigned int*)0x10009018)
#define UART_TXFF  (1 << 5)  /* Transmit FIFO full bit */

void uart_putc(char c) {
    /* Wait until transmit FIFO is not full */
    while (*UART0_FR & UART_TXFF)
        ;

    /* Write character to data register */
    *UART0_DR = (unsigned int)c;
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}

void main(void) {
    uart_puts("hello\n");

    while (1) {
        /* Hang forever */
    }
}

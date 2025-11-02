#include "uart.h"

void
uart_init(const uint16_t ubrr) {
    UBRR0L = (uint8_t)(ubrr & 0xFF);
    UBRR0H = (uint8_t)(ubrr >> 8);
    UCSR0B = _BV(TXEN0);
    UCSR0C = _BV(UCSZ01) | _BV(UCSZ00);
}

void
uart_send_byte(uint8_t data) {
    while (!(UCSR0A & _BV(UDRE0)));
    UDR0 = data;
    while (!(UCSR0A & _BV(TXC0)));
}

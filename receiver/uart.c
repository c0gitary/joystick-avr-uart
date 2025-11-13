#include "uart.h"

void
uart_init(const uint16_t ubrr)
{
    UBRR1L = (uint8_t)(ubrr & 0xFF);
    UBRR1H = (uint8_t)(ubrr >> 8);
    UCSR1B = _BV(RXEN0) | _BV(RXCIE1);
    UCSR1C = _BV(UCSZ01) | _BV(UCSZ00);
}


uint8_t
uart_available(void)
{
    return (UCSR1A & _BV(RXC1));
}


uint8_t
uart_receive_byte(void)
{
    while(!uart_available()){}
    return UDR1;
}

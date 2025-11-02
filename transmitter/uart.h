
#ifndef __AVR_UART_H__
#define __AVR_UART_H__

#include "defs.h"

void uart_init(const uint16_t ubrr);

void uart_send_byte(uint8_t data);

#endif // __AVR_UART_H__

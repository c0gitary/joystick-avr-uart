
#ifndef __UART_H__
#define __UART_H__

#include "defs.h"

void uart_init(const uint16_t ubrr);

uint8_t uart_available(void);

uint8_t uart_receive_byte(void);

#endif // __UART_H__

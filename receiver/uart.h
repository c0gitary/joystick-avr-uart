#ifndef UART_H
#define UART_H

#include "defs.h"

#define CALCBAUD 103//((16000000 / 16 * 9600) - 1)

struct Packet
{
    uint16_t stick1x;
    uint16_t stick1y;
    uint16_t stick2x;
    uint16_t stick2y;
    uint8_t  button1;
    uint8_t  button2;
    uint16_t crc16;
} __PACKED;

__COLD
__STATIC_INLINE
void
uart_init(void)
{
    UCSR1B = _BV(RXEN1);
    UCSR1C = _BV(UCSZ11) | _BV(UCSZ10);
    UBRR1H = (CALCBAUD) >> 8;
    UBRR1L = (CALCBAUD) & 0xFF;
}

__HOT
__ALWAYS_INLINE
__STATIC_INLINE 
uint8_t
uart_available(void)
{
    return UCSR1A & _BV(RXC1);
}

__HOT
__STATIC_INLINE
uint8_t
uart_packet_read(struct Packet* packet)
{
    uint8_t* data = (uint8_t*)packet;
    register uint8_t timeout = 0;
    for(register uint8_t i = 0; i < sizeof(struct Packet); i++)
    {
        while(!uart_available())
        {
            if(++timeout >= 3) return 0;
            delay_ms(1);
        }
        data[i] = UDR1;
        timeout = 0;
    }
    return 1;
}

__HOT
__STATIC_INLINE
uint16_t
uart_packet_check_crc16(const struct Packet* const packet)
{
    uint16_t crc = 0x0000;
    const uint8_t* data = (const uint8_t*)packet;
    const uint8_t size = sizeof(struct Packet) - sizeof(uint16_t);
    for(uint8_t i = 0; i < size; i++)
    {
        crc = _crc_xmodem_update(crc, data[i]);
    }
    return crc;
}

__HOT
__STATIC_INLINE
uint8_t 
uart_is_packet_valid(const struct Packet* const packet)
{
    return uart_packet_check_crc16(packet) == packet->crc16;
}

#endif // UART_H

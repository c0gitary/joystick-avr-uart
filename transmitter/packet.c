#include "packet.h"

void
packet_send(struct Packet* packet)
{
    packet->crc16 = packet_crc16(packet);
    const uint8_t* data = (const uint8_t*)packet;

    uart_send_byte('a');
    uart_send_byte('b');

    for(uint8_t i = 0; i < sizeof(struct Packet); i++)
    {
        uart_send_byte(data[i]);
    }
}


uint16_t
packet_crc16(const struct Packet* packet)
{
    uint16_t crc = 0x0000;
    const uint8_t* data = (const uint8_t*)packet;
    for(uint8_t i = 0; i < sizeof(struct Packet) - sizeof(packet->crc16); i++)
    {
        crc = _crc_xmodem_update(crc, data[i]);
    }
    return crc;
}

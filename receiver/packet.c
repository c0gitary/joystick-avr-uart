 #include "packet.h"

uint8_t
packet_receive(struct Packet* packet)
{
    uint8_t* data = (uint8_t*)packet;
    uint8_t sync_count = 0;
    // uint8_t timeout = 0;

    while(sync_count < 2)
    {
        const uint8_t byte = uart_receive_byte();
        
        PORTB ^= _BV(5);
        // if(byte == 'e') return 0;

        if(byte == 'a' && sync_count == 0) 
        {
            sync_count = 1;
        }
        else if(byte == 'b' && sync_count == 1) 
        {
            sync_count = 2;
        }
        else 
        {
            sync_count = 0;
        }
    }

    for(uint8_t i = 0; i < sizeof(struct Packet); i++)
    {
        data[i] = uart_receive_byte(); 
    }
    return (packet_crc16(packet) == packet->crc16);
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

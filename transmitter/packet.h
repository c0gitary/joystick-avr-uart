
#ifndef __ROBOT_PACKET_H__
#define __ROBOT_PACKET_H__

#include "defs.h"
#include "uart.h"

struct Packet
{
    uint16_t s1x;
    uint16_t s1y;
    uint16_t s2x;
    uint16_t s2y;
    uint8_t  key1;
    uint8_t  key2;
    uint8_t  key3;
    uint16_t crc16;
} __attribute__((packed));

void packet_send(struct Packet* packet);

uint16_t packet_crc16(const struct Packet* packet);



#endif // __ROBOT_PACKET_H__

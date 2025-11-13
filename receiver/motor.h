
#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "defs.h"
#include "pwm.h"
#include "packet.h"

struct Motor
{
    uint8_t speed1;
    uint8_t speed2;
    const struct Packet* packet;
};

void motor_init(struct Motor*, const struct Packet*);

void motor_stop(struct Motor*);

void motor_write(struct Motor*);

#endif // __MOTOR_H__

#include "motor.h"

static __ATTR_ALWAYS_INLINE__
void
__motor_update(const struct Motor* motor)
{
    pwm_write(PIN_PWM_1, motor->speed1);
    pwm_write(PIN_PWM_2, motor->speed2);
}


void 
motor_init(struct Motor* motor, const struct Packet* packet)
{
    motor->speed1 = 0;
    motor->speed2 = 0;
    motor->packet = packet;
}


void 
motor_write(struct Motor* motor)
{
    __motor_update(motor);
}

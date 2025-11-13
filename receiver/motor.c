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
motor_stop(struct Motor* motor)
{
    motor->speed1 = MOTOR_LEFT_STOP;
    motor->speed2 = MOTOR_RIGHT_STOP;
    __motor_update(motor);
}


void
motor_write(struct Motor* motor)
{
    const int8_t kx = MAP(motor->packet->s1x, 0, 1023, -10, 10);
    const int8_t ky = MAP(motor->packet->s1y, 0, 1023, -10, 10);
    motor->speed2 = PWM_MID + (ky - kx);
    motor->speed1 = PWM_MID - (ky + kx);
    __motor_update(motor);
}

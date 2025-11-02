
#ifndef __PWM_H__
#define __PWM_H__

#include "defs.h"

void pwm_init(void);

void pwm_write(const uint8_t pinPwm, const uint8_t val);

#endif // __PWM_H__

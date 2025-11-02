
#ifndef __ROBOT_DEFS_H__
#define __ROBOT_DEFS_H__

#ifndef __AVR_ATmega328PB__
    #define __AVR_ATmega328PB__
#endif // __AVR_ATmega328PB__

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <util/crc16.h>
#include <stdint.h>

#define PIN_PWM_1 PB1
#define PIN_PWM_2 PB2
#define PIN_D1 PD7
#define PIN_D2 PD4
#define PIN_SDA PC4
#define PIN_SCL PC5

#define PWM_MIN 83
#define PWM_MAX 103
#define PWM_MID 93

#define ABS(__x) ((__x) < 0 ? -(__x) : (__x))

#define MAP(x, inmin, inmax, outmin, outmax)\
    ((x - inmin) * (outmax - outmin) / (inmax - inmin) + outmin)


#endif // __ROBOT_DEFS_H__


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

#define MOTOR_RIGHT_MAX_SPEED   PWM_MAX
#define MOTOR_RIGHT_STOP        PWM_MID
#define MOTOR_RIGHT_MIN_SPEED   PWM_MIN
#define MOTOR_LEFT_MAX_SPEED    PWM_MIN
#define MOTOR_LEFT_STOP         PWM_MID
#define MOTOR_LEFT_MIN_SPEED    PWM_MAX

#define LED_ON PORTB |= _BV(5);
#define LED_OFF PORTB &= ~_BV(5);


#define ABS(__x) ((__x) < 0 ? -(__x) : (__x))

#define MAP(x, inmin, inmax, outmin, outmax)\
    ((x - inmin) * (outmax - outmin) / (inmax - inmin) + outmin)

#define CONSTRAIN(value, min_val, max_val) \
    ((value) < (min_val) ? (min_val) : ((value) > (max_val) ? (max_val) : (value)))


#define MBLOCK(__x) do {__x;} while(0)


#endif // __ROBOT_DEFS_H__

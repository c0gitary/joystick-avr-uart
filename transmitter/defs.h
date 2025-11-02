
#ifndef __ROBOT_DEFS_H__
#define __ROBOT_DEFS_H__

#ifndef __AVR_ATmega328PB__
    #define __AVR_ATmega328PB__
#endif // __AVR_ATmega328PB__

#include <avr/io.h>
#include <util/delay.h>
#include <util/crc16.h>
#include <stdint.h>

enum {
    DIR_FORWARD,
    DIR_BACKWARD,
    DIR_LEFT,
    DIR_RIGHT
};

enum {
    PIN_S1X,  // PC0
    PIN_S1Y,  // PC1
    PIN_S2X,  // PC2
    PIN_S2Y,  // PC3

    PIN_LED,
    PIN_KEY1,
    PIN_KEY2,
    PIN_KEY3
};

#endif//

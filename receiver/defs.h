#ifndef DEFINES_H
#define DEFINES_H

#ifndef __AVR_ATmega328PB__
    #define __AVR_ATmega328PB__
#endif

#include <avr/io.h>
#include <util/crc16.h>
#include <avr/interrupt.h>

#define __STATIC_INLINE static inline
#define __HOT __attribute__((hot))
#define __COLD __attribute__((cold))
#define __NORETURN __attribute__((noreturn))
#define __PACKED __attribute__((packed))
#define __ALWAYS_INLINE __attribute__((always_inline))

#endif // DEFINES_H
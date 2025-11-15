#include "ledline.h"

#define __SET_PORT(__port) PORTD |= _BV(__port)

#define __CLR_PORT(__port) PORTD &= ~_BV(__port)

#define __NOP6() \
    __asm__ volatile("nop");\
    __asm__ volatile("nop");\
    __asm__ volatile("nop");\
    __asm__ volatile("nop");\
    __asm__ volatile("nop");\
    __asm__ volatile("nop")

#define __NOP1() __asm__ volatile("nop")

static inline
void
__send_byte(uint8_t __pin, uint8_t __byte)
{
    for(int8_t i = 7; i >= 0; i--)
    {
        if(__byte & _BV(i))
        {
            __SET_PORT(__pin);
            __NOP6();
            __CLR_PORT(__pin);
            __NOP1();
        }
        else
        {
            __SET_PORT(__pin);
            __NOP1();
            __CLR_PORT(__pin);
            __NOP6();
        }
    }
}



void
ledline_init(const uint8_t dpin)
{
    DDRD |= _BV(dpin);
    PORTD &= ~_BV(dpin);
}


void
ledline_set_color(const uint8_t dpin, struct RGBColor* color)
{
    __send_byte(dpin, color->g);
    __send_byte(dpin, color->r);
    __send_byte(dpin, color->b);
}


void
ledline_clear(const uint8_t dpin)
{
    __send_byte(dpin, 0);
    __send_byte(dpin, 0);
    __send_byte(dpin, 0);
}

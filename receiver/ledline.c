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

#define __NOP1() \
    __asm__ volatile("nop")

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
ledline_init(struct LedlineData* lld)
{
    DDRD |= _BV(lld->pin);
    PORTD &= ~_BV(lld->pin);
}


void
ledline_update(struct LedlineData* lld)
{
    for(uint8_t i = lld->count; i; i--)
    {
        __send_byte(lld->pin, lld->color.r);
        __send_byte(lld->pin, lld->color.g);
        __send_byte(lld->pin, lld->color.b);
    }
}


void
ledline_clear(struct LedlineData* lld)
{
    lld->color = (struct RGBColor){0, 0, 0};
    for(uint8_t i = lld->count; i; i--)
    {
        __send_byte(lld->pin, lld->color.r);
        __send_byte(lld->pin, lld->color.g);
        __send_byte(lld->pin, lld->color.b);
    }
}


void
ledline_clear_image(struct LedlineData* lld)
{
    for(uint8_t i = lld->count; i; i--)
    {
        __send_byte(lld->pin, 0);
        __send_byte(lld->pin, 0);
        __send_byte(lld->pin, 0);
    }
}
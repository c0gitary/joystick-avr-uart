#ifndef __DELAY_H__
#define __DELAY_H__

#include "defs.h"

volatile uint16_t __timer0_ovr_count = 0;

__COLD 
__STATIC_INLINE 
void
delay_init(void)
{
    TCCR0A = 0;
    TCCR0B = (1 << CS01) | (1 << CS00);
    TIMSK0 |= (1 << TOIE0);
    sei();    
}

ISR(TIMER0_OVF_vect){__timer0_ovr_count++;}


__HOT 
__STATIC_INLINE 
void
delay_ms(const uint32_t ms)
{
    uint16_t start_time = __timer0_ovr_count;
    while((__timer0_ovr_count - start_time) < ms)
        asm volatile("nop");
    
}

#endif
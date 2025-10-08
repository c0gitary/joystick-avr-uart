#include "defs.h"
#include "delay.h"
#include "uart.h"

#define PIN_LED_1 PD7
#define PIN_LED_2 PD4

#define led_init()\
    DDRD |= _BV(PD7);\
    DDRD |= _BV(PD4)

#define led_1_write(__state)\
    ((__state) ? (PORTD |= _BV(PD7)) : (PORTD &= ~_BV(PD7)))

#define led_2_write(__state)\
    ((__state) ? (PORTD |= _BV(PD4)) : (PORTD &= ~_BV(PD4)))

#define PIN_PWM_1 PB1
#define PIN_PWM_2 PB2

#define pwm_init()\
    DDRB |= _BV(PB1);\
    DDRB |= _BV(PB2);\
    PORTB &= ~_BV(PB1);\
    PORTB &= ~_BV(PB2);\
    TCCR1A |= _BV(COM1A1) | _BV(WGM10) | _BV(WGM11);\
    TCCR1B |= _BV(CS11)

#define pwm_1_write(__val)\
    OCR1A = (uint16_t)__val

#define pwm_2_write(__val)\
    OCR1B = (uint16_t)__val

int main(void)
{
    delay_init();
    led_init();
    uart_init();

    pwm_init();

    while(1)
    {
        struct Packet packet;
        if(uart_packet_read(&packet))
        {
            if(uart_is_packet_valid(&packet))
            {
                pwm_1_write(packet.stick2x);
            }
        } 
    }
}

#include "defs.h"
#include "delay.h"
#include "uart.h"

#define PIN_LED_1 PD7
#define PIN_LED_2 PD4

#define MULT (F_CPU / 1000000UL) / 8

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
    TCCR1A = _BV(WGM11) | _BV(WGM10) | _BV(COM1A1) | _BV(COM1B1);\
    TCCR1B = _BV(CS11) | _BV(CS10);\
    TCNT1 = 0

#define pwm_1_write(__val)\
    OCR1A = (__val)

#define pwm_2_write(__val)\
    OCR1B = (uint16_t)(__val)

#define constrain(x, l, h) ((x) > (l) ? (l) : (x) > (h) ? (h) : (x))

#define map(x, inmin, inmax, outmin, outmax)\
    ((x - inmin) * (outmax -outmin) / (inmax - inmin) + outmax)


#define MOTOR_PWM_MAX 370
#define MOTOR_PWM_MIN 50

__STATIC_INLINE
void
motor_1_write(const uint16_t val)
{
    
}

int main(void)
{
    delay_init();
    led_init();
    uart_init();

    pwm_init();

    while(1)
    {   
        const uint16_t i = 00;

        pwm_1_write(370 - i);
        pwm_2_write(i);

                

        // struct Packet packet;
        // if(uart_packet_read(&packet))
        // {
        //     if(uart_is_packet_valid(&packet))
        //     {
        //         if(packet.stick2x < 300) {
        //             pwm_1_write(60);
        //             pwm_2_write(60);
        //             // pwm_1_write(map(packet.stick2x, 0, 1023, 50, 320));
        //         }
        //         else if(packet.stick2x > 700)
        //         {
        //             pwm_1_write(320);
        //             pwm_2_write(320);
        //         }
        //         else 
        //         {
        //             pwm_1_write(10);
        //             pwm_2_write(10);
        //         }
        //     }
        // } 
    }
}


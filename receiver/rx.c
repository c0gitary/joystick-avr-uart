#include "packet.h"
#include "uart.h"
#include "pwm.h"
#include "motor.h"


int
main(void)
{
    struct Packet packet;
    struct Motor motor;

    DDRB |= _BV(PB5);

    uart_init(103);
    pwm_init();

    motor_init(&motor, &packet);
    motor_stop(&motor);

    sei();

    while(1)
    {

        if(packet_receive(&packet))
        {
            motor_write(&motor);
            PORTB ^= _BV(5);
        }
        else
        {
            motor_stop(&motor);
        }

    }
}

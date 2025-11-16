#include "defs.h"
#include "packet.h"
#include "uart.h"
#include "pwm.h"
#include "motor.h"
#include "twi.h"
#include "matrix_8x8.h"
#include "ledline.h"

// 00000000 00000000 00011000 00111100 00111100 00011000 00000000 00000000

const uint8_t matrix_e[8] = {
    0b00000000,
    0b00000000,
    0b01111100,
    0b01111100,
    0b01111100,
    0b01111100,
    0b00000000,
    0b00000000
};

const uint8_t matrix_h[8] = {
    0b00011100,
    0b00111110,
    0b01111100,
    0b11111000,
    0b11111000,
    0b01111100,
    0b00111110,
    0b00011100
};


int
main(void)
{
    struct Packet packet;
    struct Motor motor;
    struct LedlineData ledline1 = {
      .count = 13,
      .pin = PIN_D2,
      .color = (struct RGBColor){255, 255, 255}
    };


    DDRB |= _BV(PB5);
    DDRD |= _BV(PIN_D2);

    PORTD |= _BV(PIN_D2);

    uart_init(103);
    twi_init();
    pwm_init();
    ledline_init(&ledline1);
    motor_init(&motor, &packet);

    motor_stop(&motor);

    uint8_t curImg = 0;
    uint16_t counter = 0;

    matrix_send_image(MATRIX_ADDR_0, matrix_e);
    matrix_send_image(MATRIX_ADDR_1, matrix_e);

    while(1)
    {

        if(packet_receive(&packet))
        {
            motor_write(&motor);

            if(packet.key1)
            {
                ledline1.color = (struct RGBColor){255, 255, 255};
            }
            else
            {
                ledline1.color = (struct RGBColor){0, 0, 0};
            }
            ledline_update(&ledline1);
            PORTB ^= _BV(5);
        }

        counter++;
        if (counter >= 100)
        {
            counter = 0;
            if (curImg == 0)
            {
                matrix_send_image(MATRIX_ADDR_0, matrix_h);
                matrix_send_image(MATRIX_ADDR_1, matrix_h);
                curImg = 1;
            }
            else
            {
                matrix_send_image(MATRIX_ADDR_0, matrix_e);
                matrix_send_image(MATRIX_ADDR_1, matrix_e);
                curImg = 0;
            }
        }


    }
}

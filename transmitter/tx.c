#include "defs.h"
#include "uart.h"
#include "adc.h"
#include "packet.h"



int
main(void)
{
    uart_init(103);
    adc_init();

    DDRB |= (1 << PB5);
    DDRD &= ~(_BV(PIN_KEY1) | _BV(PIN_KEY2) | _BV(PIN_KEY3));
    PORTD |= _BV(PIN_KEY1) | _BV(PIN_KEY2) | _BV(PIN_KEY3);

    while(1) {
        struct Packet packet;

        packet.s1x = adc_read(PIN_S1X);
        packet.s2x = adc_read(PIN_S2X);
        packet.s1y = adc_read(PIN_S1Y);
        packet.s2y = adc_read(PIN_S2Y);
        packet.key1 = !(PIND & _BV(PIN_KEY1));
        packet.key2 = !(PIND & _BV(PIN_KEY2));
        packet.key3 = !(PIND & _BV(PIN_KEY3));
        packet.crc16 = 0;

        packet_send(&packet);

        // _delay_ms(50);
    }
}

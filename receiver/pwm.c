#include "pwm.h"

void
pwm_init(void)
{
    DDRB |= _BV(PIN_PWM_1) | _BV(PIN_PWM_2);
    TCCR1A = _BV(COM1A1) | _BV(COM1B1) | _BV(WGM11)| _BV(WGM10);
    TCCR1B = _BV(WGM12) | _BV(CS02);

    OCR1A = 0;
    OCR1B = 0;
}


void
pwm_write(const uint8_t pinPwm, const uint8_t val)
{
    if(pinPwm == PIN_PWM_1) OCR1A = val;
    else if(pinPwm == PIN_PWM_2) OCR1B = val;
}

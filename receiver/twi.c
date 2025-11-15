#include "twi.h"


uint8_t
twi_start(uint8_t address)
{
    TWCR0 = _BV(TWINT) | _BV(TWSTA) | _BV(TWEN);
    while (!(TWCR0 & _BV(TWINT)));

    if ((TWSR0 & 0xF8) != 0x08) {
        return 0;
    }

    TWDR0 = (address << 1);
    TWCR0 = _BV(TWINT) | _BV(TWEN);
    while (!(TWCR0 & _BV(TWINT)));

    return (TWSR0 & 0xF8) == 0x18;
}


void
twi_stop(void)
{
    TWCR0 = _BV(TWINT) | _BV(TWSTO) | _BV(TWEN);
    while (TWCR0 & _BV(TWSTO));
}


void
twi_init(void)
{
    TWSR0 = 0;
    TWBR0 = (uint8_t)TWI_FREQ(100);

    TWCR0 = _BV(TWEN);
}

uint8_t
twi_write(const uint8_t data)
{
    TWDR0 = data;
    TWCR0 = _BV(TWINT) | _BV(TWEN);
    while(!(TWCR0 & _BV(TWINT)));
    return (TWSR0 & 0xF8) == 0x28;
}

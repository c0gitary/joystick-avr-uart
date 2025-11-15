#include "matrix_8x8.h"

void
matrix_send_image(const uint8_t addr, const uint8_t* d)
{
    if (!twi_start(addr)) {
        twi_stop();
        return;
    }

    if (!twi_write(REG_8X8_DATA + 1)) {
        twi_stop();
        return;
    }

    for (uint8_t i = 0; i < 8; i++) {
        if (!twi_write(d[i])) {
            twi_stop();
            return;
        }
    }

    twi_stop();
}

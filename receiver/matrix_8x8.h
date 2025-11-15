
#ifndef __MATRIX_8X8_H__
#define __MATRIX_8X8_H__

#include "defs.h"
#include "twi.h"
#include "packet.h"


#define MATRIX_ADDR_0 0x09
#define MATRIX_ADDR_1 0x0A

#define REG_8X8_DATA 0x10

void matrix_send_image(const uint8_t addr, const uint8_t* data);

#define MATRIX_SEND(data) MBLOCK(matrix_send_image(MATRIX_ADDR_0, data); _delay_ms(10); matrix_send_image(MATRIX_ADDR_1, data); _delay_ms(10);)

#endif //

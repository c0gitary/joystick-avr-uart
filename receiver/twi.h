
#ifndef __TWI_H__
#define __TWI_H__

#include "defs.h"

#define TWI_FREQ(__freq) ((F_CPU / (__freq)) - 16) / 2

void twi_init(void);

uint8_t twi_start(uint8_t addr);

void twi_stop(void);

uint8_t twi_write(const uint8_t data);

#endif //__TWI_H__


#ifndef __ADC_H__
#define __ADC_H__

#include "defs.h"

void adc_init(void);

uint16_t adc_read(const uint8_t pin);

#endif // __ADC_H__


#ifndef __LEDLINE_H__
#define __LEDLINE_H__

#include "defs.h"

struct RGBColor
{
    uint8_t g;
    uint8_t r;
    uint8_t b;
};

void ledline_init(const uint8_t dpin);

void ledline_set_color(const uint8_t dpin, struct RGBColor* color);

void ledline_clear(const uint8_t dpin);

#endif // __LEDLINE_H__

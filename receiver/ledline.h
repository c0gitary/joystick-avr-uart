
#ifndef __LEDLINE_H__
#define __LEDLINE_H__

#include "defs.h"

struct RGBColor
{
    uint8_t g;
    uint8_t r;
    uint8_t b;
};

struct LedlineData
{
    uint8_t pin;
    uint8_t count;
    struct RGBColor color;
};

void ledline_init(struct LedlineData* lld);

void ledline_update(struct LedlineData* lld);

void ledline_clear(struct LedlineData* lld);

void ledline_clear_image(struct LedlineData* lld);

#endif // __LEDLINE_H__

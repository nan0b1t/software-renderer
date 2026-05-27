#ifndef COLOR_H
#define COLOR_H

#include <X11/Xlib.h>
#include <stdint.h>

typedef struct {
    unsigned long rmask, gmask, bmask;
    int rshift, gshift, bshift;
} VisualInfo;

VisualInfo getVisualInfo(Visual *visual);
unsigned long rgbToPixel(VisualInfo *vi, uint8_t r, uint8_t g, uint8_t b);

#endif

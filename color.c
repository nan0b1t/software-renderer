#include <X11/Xlib.h>
#include <stdint.h>
#include "color.h"

VisualInfo getVisualInfo(Visual *visual) {
    VisualInfo vi;
    vi.rmask = visual->red_mask;
    vi.gmask = visual->green_mask;
    vi.bmask = visual->blue_mask;

    uint32_t m;
    vi.rshift = 0;
    for (m = vi.rmask; m && !(m & 1); m >>= 1) vi.rshift++;

    vi.gshift = 0;
    for (m = vi.gmask; m && !(m & 1); m >>= 1) vi.gshift++;

    vi.bshift = 0;
    for (m = vi.bmask; m && !(m & 1); m >>= 1) vi.bshift++;

    return vi;
}

uint32_t rgbToPixel(VisualInfo *vi, uint8_t r, uint8_t g, uint8_t b) {
    return ((uint32_t)r << vi->rshift) | ((uint32_t)g << vi->gshift) | ((uint32_t)b << vi->bshift);
}

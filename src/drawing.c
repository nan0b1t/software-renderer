#include <stdint.h>
#include "drawing.h"

void drawRect(int sX, int sY, int width, int height, uint32_t color, Canvas* canvas) {
    if (sX < 0) {
        width += sX;
        sX = 0;
    }

    if (sY < 0) {
        height += sY;
        sY = 0;
    }

    if (width <= 0 || height <= 0 || sX >= canvas->width || sY >= canvas->height) {
        return;
    }

    int eX = sX + width;
    eX = (eX < canvas->width) ? (eX) : (canvas->width);

    int eY = sY + height;
    eY = (eY < canvas->height) ? (eY) : (canvas->height);

    for (int y = sY; y < eY; y++) {
        uint32_t* pixel = &canvas->frame[y * canvas->width + sX];

        for (int x = 0; x < width; x++) {
            *pixel++ = color;
        }
    }

}

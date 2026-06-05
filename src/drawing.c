#include <stdint.h>
#include <stdlib.h>
#include "drawing.h"
#include "vertex.h"
#include "vector.h"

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

Vec2 worldToScreen(Vertex* vertex, int width, int height) {
    return (Vec2) {
        .x = width * (((vertex->x / vertex->z) + 1) / 2),
        .y = height * (((vertex->y / vertex->z) + 1) / 2),
    };
}

void drawModel(Model *model, Canvas* canvas) {
    for (int i = 0; i < model->numVerticies; i++) {
        Vec2 position = worldToScreen(&(model->verticies[i]), canvas->width, canvas->height);
        drawRect(position.x, position.y, 20, 20, rgbToPixel(&canvas->visualInfo, 255, 0, 0), canvas);
    }
}

void drawLine(Vec2 start, Vec2 end, Canvas *canvas, uint32_t color) {
    int x0 = start.x;
    int y0 = start.y;
    int x1 = end.x;
    int y1 = end.y;

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int err = dx - dy;

    for (;;) {
        if ((unsigned)x0 < (unsigned)canvas->width &&
            (unsigned)y0 < (unsigned)canvas->height) {
            canvas->frame[y0 * canvas->width + x0] = color;
        }

        if (x0 == x1 && y0 == y1) break;

        int e2 = err << 1;

        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }

        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

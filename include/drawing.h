#ifndef DRAWING_H
#define DRAWING_H
#include "canvas.h"
#include "model.h"
#include "vector.h"

void drawRect(int sX, int sY, int width, int height, uint32_t color, Canvas* canvas);
void drawModel(Model *model, Canvas* canvas);
void drawLine(Vec2 start, Vec2 end, Canvas *canvas, uint32_t color);

#endif

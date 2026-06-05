#ifndef CANVAS_H
#define CANVAS_H

#include <X11/Xlib.h>
#include <X11/extensions/XShm.h>
#include "window.h"
#include <stdint.h>

typedef struct {
    uint32_t* frame;
    int width;
    int height;
    EzWindow* window;
    VisualInfo visualInfo;
    void *platformData;
} Canvas;

void initCanvas(EzWindow EzWindow, Canvas* canvas);
void killCanvas(Canvas* canvas, EzWindow* ezWindow);
void drawCanvas(const Canvas* canvas, EzWindow* ezWindow);
void fillWithGarbage(Canvas* canvas);

#endif

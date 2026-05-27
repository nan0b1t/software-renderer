#ifndef CANVAS_H
#define CANVAS_H

#include <X11/Xlib.h>
#include <X11/extensions/XShm.h>
#include "window.h"

typedef struct {
    XImage* image;
    GC gc;
    XShmSegmentInfo shmInfo;
} Canvas;

void initCanvas(EzWindow EzWindow, Canvas* canvas);
void killCanvas(Canvas* canvas, EzWindow* ezWindow);
void drawCanvas(const Canvas* canvas, EzWindow* ezWindow);
void drawRect(int x, int y, int width, int height, unsigned int color);

#endif

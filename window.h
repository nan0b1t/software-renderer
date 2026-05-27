#ifndef WINDOW_H
#define WINDOW_H

#include "color.h"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdbool.h>

typedef struct EzWindow {
    int width;
    int height;
    char* name;
    bool shouldRun;
    Window xWindow;
    Display* display;
    Atom wmDeleteMessage;
    bool exposed;
    VisualInfo visInfo;
} EzWindow;

EzWindow getEzWindow(int width, int height, const char* name);
void updateWindow(EzWindow* window);
void killWindow(EzWindow* window);
void clearWindow(EzWindow* window);
void flushWindow(EzWindow* window);

#endif

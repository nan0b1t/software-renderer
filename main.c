#include "window.h"
#include <X11/Xlib.h>
#include <string.h>
#include <stdio.h>

int main() {
    EzWindow window = getEzWindow(100, 400, "test");
    GC gc = XCreateGC(window.display, window.xWindow, 0, NULL);
    XSetForeground(window.display, gc, WhitePixel(window.display, DefaultScreen(window.display)));

    while(window.shouldRun) {
        updateWindow(&window);
        clearWindow(&window);

        XDrawString(window.display, window.xWindow, gc, 50, 200, "hi", 2);

        XFlush(window.display);
    }

    killWindow(&window);

    return 0;
}

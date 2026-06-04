#include "window.h"
#include "color.h"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

EzWindow getEzWindow(int width, int height, const char* name) {
    EzWindow result;
    result.width = width;
    result.height = height;

    result.shouldRun = true;
    result.exposed = true;

    result.display = XOpenDisplay(NULL);

    if (result.display == NULL) {
        perror("failed to open display");
        exit(1);
    }

    XSetWindowAttributes attrs;
    unsigned long valuemask;

    attrs.background_pixel = BlackPixel(result.display, DefaultScreen(result.display));
    attrs.event_mask = KeyPressMask | KeyReleaseMask | ButtonPressMask | ButtonReleaseMask | ExposureMask;
    valuemask = CWBackPixel | CWEventMask;

    Window window = XCreateWindow(result.display, DefaultRootWindow(result.display), 0, 0, width, height, 0, CopyFromParent, CopyFromParent, CopyFromParent, valuemask, &attrs);
    result.xWindow = window;

    XStoreName(result.display, window, name);

    result.wmDeleteMessage = XInternAtom(result.display, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(result.display, window, &result.wmDeleteMessage, 1);
    XMapWindow(result.display, window);
    XFlush(result.display);

    result.visInfo = getVisualInfo(DefaultVisual(result.display, DefaultScreen(result.display)));

    return result;
}

void killWindow(EzWindow* window) {
    XDestroyWindow(window->display, window->xWindow);
    XCloseDisplay(window->display);
}

void updateWindow(EzWindow* window) {
    XEvent report;
    window->exposed = false;

    while (XPending(window->display)) {
        XNextEvent(window->display, &report);
        switch (report.type) {
            case Expose:
                window->exposed = true;
                break;
            case ClientMessage:
                if (report.xclient.data.l[0] == window->wmDeleteMessage) {
                    window->shouldRun = false;
                }
                break;
        }
    }
}

void clearWindow(EzWindow* window) {
    XClearWindow(window->display, window->xWindow);
}

void flushWindow(EzWindow* window) {
    XFlush(window->display);
}

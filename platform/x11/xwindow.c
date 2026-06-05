#include "window.h"
#include "color.h"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include "x11Internals.h"


EzWindow getEzWindow(int width, int height, const char* name) {
    EzWindow result;
    result.width = width;
    result.height = height;
    result.shouldRun = true;

    x11Internals* platform = malloc(sizeof(x11Internals));
    if (platform == NULL) {
        perror("failed to allocate platform data");
        exit(1);
    }

    platform->exposed = true;
    platform->display = XOpenDisplay(NULL);
    if (platform->display == NULL) {
        perror("failed to open display");
        free(platform);
        exit(1);
    }

    XSetWindowAttributes attrs;
    unsigned long valuemask;
    attrs.background_pixel = BlackPixel(platform->display, DefaultScreen(platform->display));
    attrs.event_mask = KeyPressMask | KeyReleaseMask | ButtonPressMask | ButtonReleaseMask | ExposureMask;
    valuemask = CWBackPixel | CWEventMask;

    Window window = XCreateWindow(platform->display, DefaultRootWindow(platform->display), 0, 0, width, height, 0, CopyFromParent, CopyFromParent, CopyFromParent, valuemask, &attrs);
    platform->xWindow = window;

    XStoreName(platform->display, window, name);
    platform->wmDeleteMessage = XInternAtom(platform->display, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(platform->display, window, &platform->wmDeleteMessage, 1);
    XMapWindow(platform->display, window);
    XFlush(platform->display);

    result.visInfo = getVisualInfo(DefaultVisual(platform->display, DefaultScreen(platform->display)));
    result.platformData = platform;

    return result;
}

void killWindow(EzWindow* window) {
    x11Internals* platform = (x11Internals*)window->platformData;
    XDestroyWindow(platform->display, platform->xWindow);
    XCloseDisplay(platform->display);
    free(platform);
    window->platformData = NULL;
}

void updateWindow(EzWindow* window) {
    x11Internals* platform = (x11Internals*)window->platformData;
    XEvent report;
    platform->exposed = false;
    while (XPending(platform->display)) {
        XNextEvent(platform->display, &report);
        switch (report.type) {
            case Expose:
                platform->exposed = true;
                break;
            case ClientMessage:
                if (report.xclient.data.l[0] == platform->wmDeleteMessage) {
                    window->shouldRun = false;
                }
                break;
        }
    }
}

void clearWindow(EzWindow* window) {
    x11Internals* platform = (x11Internals*)window->platformData;
    XClearWindow(platform->display, platform->xWindow);
}

void flushWindow(EzWindow* window) {
    x11Internals* platform = (x11Internals*)window->platformData;
    XFlush(platform->display);
}

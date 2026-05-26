#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

int main() {
    Display* display;
    display = XOpenDisplay(NULL);
    XSetWindowAttributes attrs;
    unsigned long valuemask;

    attrs.background_pixel = BlackPixel(display, DefaultScreen(display));
    attrs.event_mask = KeyPressMask | KeyReleaseMask | ButtonPressMask | ButtonReleaseMask | ExposureMask;
    valuemask = CWBackPixel | CWEventMask;

    if (display == NULL) {
        perror("failed to open display");
        exit(1);
    }

    Window window = XCreateWindow(display, DefaultRootWindow(display), 0, 0, 400, 400, 0, CopyFromParent, CopyFromParent, CopyFromParent, valuemask, &attrs);
    XStoreName(display, window, "cube");

    Atom wmDeleteMessage = XInternAtom(display, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(display, window, &wmDeleteMessage, 1);
    XMapWindow(display, window);
    XFlush(display);

    bool running = true;
    XEvent report;
    while (running) {
        while (XPending(display)) {
            XNextEvent(display, &report);
            switch (report.type) {
                case ClientMessage:
                    if (report.xclient.data.l[0] == wmDeleteMessage) {
                        running = 0;
                    }
                    break;
            }
        }
        usleep(100);
    }

    XDestroyWindow(display, window);
    XCloseDisplay(display);
    printf("closed\n");
    return 0;
}

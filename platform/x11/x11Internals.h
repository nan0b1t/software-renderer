#include <X11/Xlib.h>
#include <X11/extensions/XShm.h>
#include <X11/Xutil.h>
#include <stdbool.h>

typedef struct {
    XImage* image;
    GC gc;
    XShmSegmentInfo shmInfo;
} canvasX11Internals;

typedef struct {
    Window xWindow;
    Display* display;
    Atom wmDeleteMessage;
    bool exposed;
} x11Internals;


#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdbool.h>

typedef struct EzWindow {
    const int width;
    const int height;
    const char* name;
    bool shouldRun;
    Window xWindow;
    Display* display;
    Atom wmDeleteMessage;
    bool exposed;
} EzWindow;

EzWindow getEzWindow(int width, int height, const char* name);
void updateWindow(EzWindow* window);
void killWindow(EzWindow* window);
void clearWindow(EzWindow* window);
void flushWindow(EzWindow* window);

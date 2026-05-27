#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stddef.h>
#include <sys/shm.h>
#include <X11/extensions/XShm.h>
#include <stdio.h>
#include <stdlib.h>
#include "canvas.h"
#include "window.h"

void initCanvas(EzWindow EzWindow, Canvas* canvas) {
    Display* display = EzWindow.display;
    int width = EzWindow.width;
    int height = EzWindow.height;
    Window window = EzWindow.xWindow;

    canvas->gc = XCreateGC(display, window, 0, NULL);

    if (!XShmQueryExtension(display)) {
        fprintf(stderr, "MIT-SHM extension is not supported by this X server\n");
        XCloseDisplay(display);
        exit(1);
    }

    canvas->image = XShmCreateImage(display, DefaultVisual(display, DefaultScreen(display)), DefaultDepth(display, DefaultScreen(display)), ZPixmap, NULL, &(canvas->shmInfo), width, height);
    if (!canvas->image) {
        fprintf(stderr, "Failed to create SHM XImage\n");
        exit(1);
    }

    canvas->shmInfo.shmid = shmget(IPC_PRIVATE, canvas->image->bytes_per_line * canvas->image->height, IPC_CREAT | 0777);
    if (canvas->shmInfo.shmid == -1) {
        printf("Width bytes: %d, Height: %d\n", canvas->image->bytes_per_line, canvas->image->height);
        perror("shmget failed");
        exit(1);
    }

    canvas->shmInfo.shmaddr = canvas->image->data = shmat(canvas->shmInfo.shmid, 0, 0);
    if (canvas->shmInfo.shmaddr == (char *)-1) {
        perror("shmat failed");
        exit(1);
    }
    canvas->shmInfo.readOnly = False;

    if (!XShmAttach(display, &canvas->shmInfo)) {
        fprintf(stderr, "XShmAttach failed\n");
        exit(1);
    }

    XSync(display, False);
}


void killCanvas(Canvas* canvas, EzWindow* ezWindow) {
    XFreeGC(ezWindow->display, canvas->gc);

    XShmDetach(ezWindow->display, &canvas->shmInfo);
    XSync(ezWindow->display, False);

    shmctl(canvas->shmInfo.shmid, IPC_RMID, 0);

    shmdt(canvas->shmInfo.shmaddr);
    canvas->image->data = NULL;
    XDestroyImage(canvas->image);
}

void drawCanvas(const Canvas* canvas, EzWindow* ezWindow) {
    XShmPutImage(ezWindow->display, ezWindow->xWindow, canvas->gc, canvas->image, 0, 0, 0, 0, canvas->image->width, canvas->image->height, False);
}

#include <X11/X.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/shm.h>
#include <X11/extensions/XShm.h>
#include <stdio.h>
#include <stdlib.h>
#include "canvas.h"
#include "window.h"


typedef struct {
    XImage* image;
    GC gc;
    XShmSegmentInfo shmInfo;
} x11Internals;

void initCanvas(EzWindow EzWindow, Canvas* canvas) {

    Display* display = EzWindow.display;
    canvas->width = EzWindow.width;
    canvas->height = EzWindow.height;
    Window window = EzWindow.xWindow;

    canvas->frame = malloc(canvas->width * canvas->height * sizeof(uint32_t));

    x11Internals *xInternals = calloc(1, sizeof(x11Internals));
    xInternals->gc = XCreateGC(display, window, 0, NULL);

    if (!XShmQueryExtension(display)) {
        fprintf(stderr, "MIT-SHM extension is not supported by this X server\n");
        XCloseDisplay(display);
        exit(1);
    }

    xInternals->image = XShmCreateImage(display, DefaultVisual(display, DefaultScreen(display)),
        DefaultDepth(display, DefaultScreen(display)), ZPixmap, NULL, &(xInternals->shmInfo),
        canvas->width, canvas->height);

    if (!xInternals->image) {
        fprintf(stderr, "Failed to create SHM XImage\n");
        exit(1);
    }

    xInternals->shmInfo.shmid = shmget(IPC_PRIVATE, xInternals->image->bytes_per_line * xInternals->image->height, IPC_CREAT | 0777);
    if (xInternals->shmInfo.shmid == -1) {
        printf("Width bytes: %d, Height: %d\n", xInternals->image->bytes_per_line, xInternals->image->height);
        perror("shmget failed");
        exit(1);
    }

    xInternals->shmInfo.shmaddr = xInternals->image->data = shmat(xInternals->shmInfo.shmid, 0, 0);
    if (xInternals->shmInfo.shmaddr == (char *)-1) {
        perror("shmat failed");
        exit(1);
    }
    xInternals->shmInfo.readOnly = False;

    if (!XShmAttach(display, &xInternals->shmInfo)) {
        fprintf(stderr, "XShmAttach failed\n");
        exit(1);
    }

    XSync(display, False);
    canvas->platformData = xInternals;
}


void killCanvas(Canvas* canvas, EzWindow* ezWindow) {
    free(canvas->frame);

    XFreeGC(ezWindow->display, ((x11Internals *)canvas->platformData)->gc);

    XShmDetach(ezWindow->display, &((x11Internals *)canvas->platformData)->shmInfo);
    XSync(ezWindow->display, False);

    shmctl(((x11Internals *)canvas->platformData)->shmInfo.shmid, IPC_RMID, 0);

    shmdt(((x11Internals *)canvas->platformData)->shmInfo.shmaddr);
    ((x11Internals *) canvas->platformData)->image->data = NULL;
    XDestroyImage(((x11Internals *)canvas->platformData)->image);

    free(canvas->platformData);
}

void drawCanvas(const Canvas* canvas, EzWindow* ezWindow) {
    memcpy(((x11Internals *)canvas->platformData)->image->data, canvas->frame, canvas->width * canvas->height * sizeof(uint32_t));

    XShmPutImage(ezWindow->display, ezWindow->xWindow, ((x11Internals *)canvas->platformData)->gc,
        ((x11Internals *)canvas->platformData)->image, 0, 0, 0, 0, ((x11Internals *)canvas->platformData)->image->width,
        ((x11Internals *)canvas->platformData)->image->height, False);
}

void fillWithGarbage(Canvas* canvas) {
    FILE* urandom = fopen("/dev/urandom", "r");
    if (!urandom) {
        perror("Failed to open /dev/urandom");
        return;
    }

    size_t total_bytes = canvas->width * canvas->height * sizeof(uint32_t);

    size_t bytes_read = fread(canvas->frame, 1, total_bytes, urandom);
    if (bytes_read != total_bytes) {
        fprintf(stderr, "couldnt read full garbage frame.\n");
    }

    fclose(urandom);
}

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
#include "x11Internals.h"


void initCanvas(EzWindow ezWindow, Canvas* canvas) {
    x11Internals* winPlatform = (x11Internals*)ezWindow.platformData;
    Display* display = winPlatform->display;
    Window window = winPlatform->xWindow;

    canvas->width = ezWindow.width;
    canvas->height = ezWindow.height;
    canvas->frame = malloc(canvas->width * canvas->height * sizeof(uint32_t));
    canvas->visualInfo = ezWindow.visInfo;

    canvasX11Internals* xInternals = calloc(1, sizeof(canvasX11Internals));
    xInternals->gc = XCreateGC(display, window, 0, NULL);

    if (!XShmQueryExtension(display)) {
        fprintf(stderr, "MIT-SHM extension is not supported by this X server\n");
        XCloseDisplay(display);
        exit(1);
    }

    xInternals->image = XShmCreateImage(display, DefaultVisual(display, DefaultScreen(display)),
        DefaultDepth(display, DefaultScreen(display)), ZPixmap, NULL, &xInternals->shmInfo,
        canvas->width, canvas->height);
    if (!xInternals->image) {
        fprintf(stderr, "Failed to create SHM XImage\n");
        exit(1);
    }

    xInternals->shmInfo.shmid = shmget(IPC_PRIVATE,
        xInternals->image->bytes_per_line * xInternals->image->height, IPC_CREAT | 0777);
    if (xInternals->shmInfo.shmid == -1) {
        printf("Width bytes: %d, Height: %d\n", xInternals->image->bytes_per_line, xInternals->image->height);
        perror("shmget failed");
        exit(1);
    }

    xInternals->shmInfo.shmaddr = xInternals->image->data = shmat(xInternals->shmInfo.shmid, 0, 0);
    if (xInternals->shmInfo.shmaddr == (char*)-1) {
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
    x11Internals* winPlatform = (x11Internals*)ezWindow->platformData;
    canvasX11Internals* xInternals = (canvasX11Internals*)canvas->platformData;

    free(canvas->frame);
    XFreeGC(winPlatform->display, xInternals->gc);
    XShmDetach(winPlatform->display, &xInternals->shmInfo);
    XSync(winPlatform->display, False);
    shmctl(xInternals->shmInfo.shmid, IPC_RMID, 0);
    shmdt(xInternals->shmInfo.shmaddr);
    xInternals->image->data = NULL;
    XDestroyImage(xInternals->image);
    free(canvas->platformData);
    canvas->platformData = NULL;
}

void drawCanvas(const Canvas* canvas, EzWindow* ezWindow) {
    x11Internals* winPlatform = (x11Internals*)ezWindow->platformData;
    canvasX11Internals* xInternals = (canvasX11Internals*)canvas->platformData;

    memcpy(xInternals->image->data, canvas->frame, canvas->width * canvas->height * sizeof(uint32_t));
    XShmPutImage(winPlatform->display, winPlatform->xWindow, xInternals->gc,
        xInternals->image, 0, 0, 0, 0, xInternals->image->width, xInternals->image->height, False);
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


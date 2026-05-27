#include "window.h"
#include "canvas.h"
#include "color.h"
#include "time.h"
#include <stdio.h>

int r = 0;
int g = 0;
int b = 0;

double currentFrame;
double lastFrame;
double frameTime;

int main() {
    EzWindow window = getEzWindow(1920, 1080, "test");
    Canvas canvas;
    initCanvas(window, &canvas);

    lastFrame = getTimeSeconds();
    while(window.shouldRun) {
        currentFrame = getTimeSeconds();
        frameTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        updateWindow(&window);
        unsigned int* pixels = (unsigned int*)canvas.image->data;

        unsigned int color = rgbToPixel(&window.visInfo, r, g, b);
        for (int i = 0;
            i < (canvas.image->width * canvas.image-> height);
            i++) {
                pixels[i] = color;
        }
        drawCanvas(&canvas, &window);
        flushWindow(&window);

        r++; g++; b--;

    }

    killCanvas(&canvas, &window);
    killWindow(&window);

    printf("Frametime: %lf", frameTime);

    return 0;
}

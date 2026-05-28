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

        unsigned int color = rgbToPixel(&window.visInfo, r, g, b);
        for (int i = 0;
            i < (canvas.width * canvas.height);
            i++) {
                canvas.frame[i] = rgbToPixel(&window.visInfo, 255, 0, 0);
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

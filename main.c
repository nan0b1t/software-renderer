#include "window.h"
#include "canvas.h"
#include "color.h"
#include "drawing.h"

int main() {
    EzWindow window = getEzWindow(1920, 1080, "test");
    Canvas canvas;
    initCanvas(window, &canvas);

    while(window.shouldRun) {
        updateWindow(&window);
        fillWithGarbage(&canvas);
        drawRect(-100, 200, 200, 200, rgbToPixel(&window.visInfo, 200, 200, 200), &canvas);
        drawCanvas(&canvas, &window);
        flushWindow(&window);
    }

    killCanvas(&canvas, &window);
    killWindow(&window);

    return 0;
}

#include "window.h"
#include "canvas.h"

int main() {
    EzWindow window = getEzWindow(400, 400, "test");
    Canvas canvas;
    initCanvas(window, &canvas);

    while(window.shouldRun) {
        updateWindow(&window);
        clearWindow(&window);
        drawCanvas(&canvas, &window);
        flushWindow(&window);
    }

    killCanvas(&canvas, &window);
    killWindow(&window);

    return 0;
}

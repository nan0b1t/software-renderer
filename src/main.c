#include "window.h"
#include "canvas.h"
#include "color.h"
#include "drawing.h"
#include "model.h"
#include "vertex.h"


int main() {
    EzWindow window = getEzWindow(1920, 1080, "test");
    Canvas canvas;
    initCanvas(window, &canvas);

    Model model;
    getModel(&model, 4);
    setVertex(&model, 0, (Vertex){.x = -0.5, .y = -0.5, .z = 1});
    setVertex(&model, 1, (Vertex){.x = 0.5, .y = 0.5, .z = 1});
    setVertex(&model, 2, (Vertex){.x = 0.5, .y = -0.5, .z = 1});
    setVertex(&model, 3, (Vertex){.x = -0.5, .y = 0.5, .z = 1});

    while(window.shouldRun) {
        updateWindow(&window);
        fillWithGarbage(&canvas);
        drawRect(-100, 200, 200, 200, rgbToPixel(&window.visInfo, 200, 200, 200), &canvas);
        drawModel(&model, &canvas);
        drawCanvas(&canvas, &window);
        flushWindow(&window);
    }

    killCanvas(&canvas, &window);
    killWindow(&window);

    return 0;
}

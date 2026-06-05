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
    getModel(&model, 8);
    setVertex(&model, 0, (Vertex){.x = -0.5, .y = -0.5, .z = 1});
    setVertex(&model, 1, (Vertex){.x = 0.5, .y = 0.5, .z = 1});
    setVertex(&model, 2, (Vertex){.x = 0.5, .y = -0.5, .z = 1});
    setVertex(&model, 3, (Vertex){.x = -0.5, .y = 0.5, .z = 1});
    setVertex(&model, 4, (Vertex){.x = -0.5, .y = -0.5, .z = 2});
    setVertex(&model, 5, (Vertex){.x = 0.5, .y = 0.5, .z = 2});
    setVertex(&model, 6, (Vertex){.x = 0.5, .y = -0.5, .z = 2});
    setVertex(&model, 7, (Vertex){.x = -0.5, .y = 0.5, .z = 2});

    while(window.shouldRun) {
        updateWindow(&window);
        fillWithGarbage(&canvas);
        drawRect(-100, 200, 200, 200, rgbToPixel(&window.visInfo, 200, 200, 200), &canvas);
        drawLine((Vec2) {
                .x = 100, .y = 100
            },
            (Vec2) {
                .x = 120, .y = 400
            },
            &canvas,
            rgbToPixel(&window.visInfo, 0, 255, 0)
        );

        drawModel(&model, &canvas);
        drawCanvas(&canvas, &window);
        flushWindow(&window);
    }

    killCanvas(&canvas, &window);
    killWindow(&window);

    return 0;
}

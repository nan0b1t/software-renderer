#include "window.h"

int main() {
    EzWindow window = getEzWindow(100, 400, "test");

    while(window.shouldRun) {
        updateWindow(&window);
    }

    killWindow(&window);

    return 0;
}

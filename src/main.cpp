#include "graphics/Application.hpp"

int main() {
    Application app;
    if (app.start() == 0) {
        app.runForever();
    }
    app.shutdown();
    return 0;
}

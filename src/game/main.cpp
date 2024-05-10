#include "application.hpp"

#define _DEBUG
int main() {
    Application app;
    if (app.Run()) {
        return -1;
    }
    app.Shutdown();

    return 0;
}

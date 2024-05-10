#pragma once
#include "engine/error.hpp"
#include "game/game.hpp"

#include <chrono>
#include <thread>
class Application {
public:
    Application();
    ~Application();
    int Run();
    void Shutdown();

private:
    void SetIcon(const char *iconFilePath);

    void key_callback(GLFWwindow *window, int key, int scancode, int action,
                      int mods);
    void window_size_callback(GLFWwindow *window, int width, int height);

    Game *Tetris_;
    Renderer* Renderer_;
    GLFWwindow *window;
};

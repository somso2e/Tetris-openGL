#pragma once
#include "core/TetrisLogic.hpp"
#include "TetrisRenderer.hpp"

class GameUI;
#include <GLFW/glfw3.h>

enum class AppState {
    MAIN_MENU,
    GAME_MODE_MENU,
    ACTIVE,
    PAUSE,
    GAME_OVER,
    YOU_WON,
    COUNT_DOWN,
    HOTKEY_MENU,
    EDITING_HOTKEY,
    CATCHED_HOTKEY,
    ABOUT,
    HIGH_SCORE_MENU,
};
class Application {
public:
    Application();
    ~Application();
    int start();
    void runForever();
    void update();
    void shutdown();
    bool isRunning();

    core::TetrisLogic logic;
    AppState state = AppState::MAIN_MENU;
    AppState previousState = AppState::MAIN_MENU;

private:
    void keyCallback(GLFWwindow *window, int key, int scancode, int action,
                     int mods);
    void windowSizeCallback(GLFWwindow *window, int width, int height);

    GLFWwindow *m_Window;
    TetrisRenderer m_Renderer;
    double m_LastTime;

    std::unique_ptr<GameUI> m_Ui;
};

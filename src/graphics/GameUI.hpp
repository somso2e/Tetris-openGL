#include "engine/renderer.hpp"
#pragma once
#include "Settings.hpp"
#include "TetrisRenderer.hpp"

#include <GLFW/glfw3.h>

class Application;

class GameUI {
public:
    GameUI(Application *app, TetrisRenderer *renderer);
    void init();
    void processInput();
    void update();
    void render();
    void recordData();

    // UI states
    int highlightedSettingsInd = 0;
    int topModuleInd = 0;
    bool menuHighlighted = false;
    double das = 0.17;
    double arr = 0.033;
    double sds = 0.05;

    int inputCustomHotkey = -1;
    bool invalidCustomHotkey = false;
    unsigned int countDownInd = 0;
    double countDownTimer = 0.0;
    Hotkeys_t displayHotkeys;

    bool keys[350] = {false};
    bool keysProcessed[350] = {false};
    double keysRepeatTimer[350] = {0.0};

    bool isKeyPressed(int key);
    bool isKeyPressed(HotkeyAction action);
    bool isKeyHeld(int key, double repeatInterval = 0.033,
                   double repeatDelay = 0.150);
    bool isKeyHeld(HotkeyAction action, double repeatInterval = 0.033,
                   double repeatDelay = 0.150);
    static const char *getKeyName(int key);
    std::string getTime(double elapsedTime);

    void renderHotkeysMenu();
    void drawHighlightSelection(const glm::vec2 &position,
                                const glm::vec2 &size, const float &thickness,
                                const glm::vec4 &color);
    void renderGameModeSelect();
    void renderMainMenu();
    void renderAbout();
    void renderRecordsMenu();
    void renderPause();
    void renderYouWon();
    void renderGameOver();
    void renderCountDown();
    void renderScore();

    // Constants from Game
    static const glm::vec2 SETTINGS_BOX_SIZE;
    static const glm::vec2 SETTINGS_BOX_COORDS;
    static constexpr glm::vec2 DEFAULT_FONT_SIZE =
        glm::vec2(WINDOW_HEIGHT / 20.0f);
    static const auto MAX_VISIBLE_SETTINGS = 12;
    static const float PAUSE_BUTTON_SIZE;
    static const glm::vec2 PAUSE_BUTTON_COORDS;

private:
    Application *m_App;
    TetrisRenderer *m_Renderer;
};

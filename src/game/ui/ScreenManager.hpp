#pragma once
#include "engine/core/UserInput.hpp"
#include "engine/graphics/Font.hpp"
#include "engine/graphics/Renderer.hpp"
#include "game/core/Logic.hpp"
#include "game/core/Settings.hpp"
#include "game/ui/AboutScreen.hpp"
#include "game/ui/CountdownScreen.hpp"
#include "game/ui/GameEndScreen.hpp"
#include "game/ui/GameModeScreen.hpp"
#include "game/ui/GameScreen.hpp"
#include "game/ui/HighScoresScreen.hpp"
#include "game/ui/HotkeysScreen.hpp"
#include "game/ui/MainMenuScreen.hpp"
#include "game/ui/PauseScreen.hpp"

#include <glm/glm.hpp>

#include <memory>

class Application;

class ScreenManager final {
public:
    enum class AppState {
        MAIN_MENU,
        GAME_MODE_MENU,
        ACTIVE,
        PAUSE,
        GAME_OVER,
        YOU_WON,
        COUNTDOWN,
        HOTKEY_MENU,
        EDITING_HOTKEY,
        CATCHED_HOTKEY,
        ABOUT,
        HIGH_SCORE_MENU,
    };

    explicit ScreenManager(Application &app);

    void init();
    void update();
    void render();

    AppState state() const;
    void setState(AppState state);
    AppState previousState() const;
    void setPreviousState(AppState state);

    double deltaTime() const;
    std::string resourcePath(const std::string &relativePath) const;

    engine::Font &smallFont() const;
    engine::Font &bigFont() const;

    Logic &logic();

    GameScreen &gameScreen();

private:
    AbstractScreen &currentScreen();

    Application &app_;

    AppState state_;
    AppState previousState_;

    std::unique_ptr<MainMenuScreen> mainMenuScreen_;
    std::unique_ptr<GameModeScreen> gameModeScreen_;
    std::unique_ptr<HotkeysScreen> hotkeysScreen_;
    std::unique_ptr<HighScoresScreen> highScoresScreen_;
    std::unique_ptr<AboutScreen> aboutScreen_;
    std::unique_ptr<GameScreen> gameScreen_;

    std::unique_ptr<PauseScreen> pauseScreen_;
    std::unique_ptr<CountdownScreen> countdownScreen_;
    std::unique_ptr<GameEndScreen> gameEndScreen_;
};

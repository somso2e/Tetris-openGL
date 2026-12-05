#include "ScreenManager.hpp"

#include "game/core/Application.hpp"

ScreenManager::ScreenManager(Application &app)
    : app_(app)
    , state_(AppState::MAIN_MENU)
    , previousState_(AppState::MAIN_MENU) {
}

void ScreenManager::init() {
    // Everything the screens depend on is ready from here on
    mainMenuScreen_ = std::make_unique<MainMenuScreen>(*this);
    gameModeScreen_ = std::make_unique<GameModeScreen>(*this);
    hotkeysScreen_ = std::make_unique<HotkeysScreen>(*this);
    highScoresScreen_ = std::make_unique<HighScoresScreen>(*this);
    aboutScreen_ = std::make_unique<AboutScreen>(*this);
    gameScreen_ = std::make_unique<GameScreen>(*this);
    pauseScreen_ = std::make_unique<PauseScreen>(*this);
    countdownScreen_ = std::make_unique<CountdownScreen>(*this);
    gameEndScreen_ = std::make_unique<GameEndScreen>(*this);

    currentScreen().onEnter();
}

void ScreenManager::update() {
    // Input can change the state, so the screen is looked up again for update
    currentScreen().processInput();
    currentScreen().update();
}

void ScreenManager::render() {
    Screen &screen = currentScreen();
    if (screen.isOverlay()) {
        gameScreen_->render();
    }
    screen.render();
}

Screen &ScreenManager::currentScreen() {
    switch (state_) {
        case AppState::MAIN_MENU:
            return *mainMenuScreen_;
        case AppState::GAME_MODE_MENU:
            return *gameModeScreen_;
        case AppState::HOTKEY_MENU:
        case AppState::EDITING_HOTKEY:
        case AppState::CATCHED_HOTKEY:
            return *hotkeysScreen_;
        case AppState::HIGH_SCORE_MENU:
            return *highScoresScreen_;
        case AppState::ABOUT:
            return *aboutScreen_;
        case AppState::ACTIVE:
            return *gameScreen_;
        case AppState::PAUSE:
            return *pauseScreen_;
        case AppState::COUNTDOWN:
            return *countdownScreen_;
        case AppState::GAME_OVER:
        case AppState::YOU_WON:
            return *gameEndScreen_;
    }
    return *mainMenuScreen_;
}

ScreenManager::AppState ScreenManager::state() const {
    return state_;
}

void ScreenManager::setState(AppState state) {
    const Screen *previousScreen = &currentScreen();
    state_ = state;
    if (&currentScreen() != previousScreen) {
        currentScreen().onEnter();
    }
}

ScreenManager::AppState ScreenManager::previousState() const {
    return previousState_;
}

void ScreenManager::setPreviousState(AppState state) {
    previousState_ = state;
}

double ScreenManager::deltaTime() const {
    return app_.deltaTime();
}

std::string ScreenManager::resourcePath(const std::string &relativePath) const {
    return app_.resourcePath(relativePath);
}

void ScreenManager::drawHighlightSelection(const glm::vec2 &position,
                                           const glm::vec2 &size,
                                           const float &thickness,
                                           const glm::vec4 &color) {
    //Upper line
    renderer().drawQuad(position, glm::vec2(size.x, thickness), color);
    // Lower line
    renderer().drawQuad(position + glm::vec2(0.0f, size.y - thickness),
                        glm::vec2(size.x, thickness), color);
    // Left line
    renderer().drawQuad(position, glm::vec2(thickness, size.y), color);
    // Right line
    renderer().drawQuad(position + glm::vec2(size.x - thickness, 0.0f),
                        glm::vec2(thickness, size.y), color);
}

const std::unique_ptr<engine::Font> &ScreenManager::smallText() const {
    return app_.smallText();
}

const std::unique_ptr<engine::Font> &ScreenManager::bigText() const {
    return app_.bigText();
}

Logic &ScreenManager::logic() {
    return app_.logic();
}

engine::Renderer &ScreenManager::renderer() {
    return app_.renderer();
}

engine::UserInput &ScreenManager::userInput() {
    return app_.userInput();
}

GameScreen &ScreenManager::gameScreen() {
    return *gameScreen_;
}

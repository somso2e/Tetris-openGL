#include "GameModeScreen.hpp"

#include "Layout.hpp"
#include "ScreenManager.hpp"

#include <vector>

using AppState = ScreenManager::AppState;

GameModeScreen::GameModeScreen(ScreenManager &screenManager)
    : AbstractScreen(screenManager)
    , highlightedInd_(0) {
    const std::vector<const char *> names = {"CLASSIC", "40 LINES", "BACK"};

    auto pos = layout::CENTER - glm::vec2(0.0f, layout::BUTTON_SIZE.y * 1.5f);

    for (size_t i = 0; i < 3; i++) {
        btns_[i]
            .setFont(&screenManager_.smallFont())
            .setText(names[i])
            .anchorCenter()
            .setPosition(pos)
            .setSize(layout::BUTTON_SIZE)
            .setColor(Color::GRAY1)
            .setTextSize(layout::FONT_SIZE)
            .setBorderColor(Color::GRAY3)
            .setBorderThickness(5.0f)
            .setPadding(5.0f);
        pos.y += layout::BUTTON_SIZE.y + 2.5f;
    }
}

void GameModeScreen::update() {
}

void GameModeScreen::render() {
    for (size_t i = 0; i < 3; i++) {
        btns_[i].setBorder(highlightedInd_ == i);
        btns_[i].draw();
    }
}

void GameModeScreen::processInput() {
    engine::UserInput &userInput = engine::userInput();
    if (userInput.isKeyPressed(GLFW_KEY_UP)) {
        highlightedInd_ = std::max(0, highlightedInd_ - 1);
    } else if (userInput.isKeyPressed(GLFW_KEY_DOWN)) {
        highlightedInd_ = std::min(2, highlightedInd_ + 1);
    } else if (userInput.isKeyPressed(GLFW_KEY_ENTER)) {
        activate(highlightedInd_);
    }
}
void GameModeScreen::activate(int index) {
    Logic &logic = screenManager_.logic();
    highlightedInd_ = 0;
    switch (index) {
        case 0:
            // Classic button
            logic.setGameMode(Logic::GameMode::CLASSIC);
            screenManager_.gameScreen().restart();
            break;
        case 1:
            // 40 Lines buton
            logic.setGameMode(Logic::GameMode::FOURTY_LINES);
            screenManager_.gameScreen().restart();
            break;
        case 2:
            // BACK buton
            screenManager_.setState(AppState::MAIN_MENU);
            break;
    }
}

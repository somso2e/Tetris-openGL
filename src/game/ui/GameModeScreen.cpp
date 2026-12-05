#include "GameModeScreen.hpp"

#include "engine/graphics/Renderer.hpp"
#include "engine/utils/utils.hpp"
#include "ScreenManager.hpp"

#include <vector>

using AppState = ScreenManager::AppState;

GameModeScreen::GameModeScreen(ScreenManager &screenManager)
    : Screen(screenManager)
    , highlightedInd_(0)
    , btns_({engine::LabeledBox(screenManager_.smallText()),
             engine::LabeledBox(screenManager_.smallText()),
             engine::LabeledBox(screenManager_.smallText())}) {
    const std::vector<const char *> names = {"CLASSIC", "40 LINES", "BACK"};

    static const auto size = engine::relative(1.0f / 3, 1.0f / 9);
    auto pos = engine::relative(0.5f, 0.5f) - glm::vec2(0.0, size.y * 1.5);

    for (size_t i = 0; i < 3; i++) {
        btns_[i]
            .setText(names[i])
            .anchorCenter()
            .setPosition(pos)
            .setSize(size)
            .setColor(Color::GRAY1)
            .setTextSize(DEFAULT_FONT_SIZE)
            .setBorderColor(Color::GRAY3)
            .setBorderThickness(5.0f)
            .setPadding(5.0f);
        pos.y += size.y + 2.5f;
    }
}

void GameModeScreen::update() {
}

void GameModeScreen::render() {
    for (size_t i = 0; i < 3; i++) {
        btns_[i].setBorderThickness(highlightedInd_ == i ? 5.0f : 0.0f);
        btns_[i].draw();
    }
}

void GameModeScreen::processInput() {
    engine::UserInput &userInput = screenManager_.userInput();
    Logic &logic = screenManager_.logic();

    if (userInput.isKeyPressed(GLFW_KEY_UP)) {
        if (highlightedInd_ > 0) {
            highlightedInd_--;
        }
    } else if (userInput.isKeyPressed(GLFW_KEY_DOWN)) {
        // total of 3 buttons on the game mode menu
        if (highlightedInd_ < 2) {
            highlightedInd_++;
        }
    } else if (userInput.isKeyPressed(GLFW_KEY_ENTER)) {
        switch (highlightedInd_) {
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
        highlightedInd_ = 0;
    }
}

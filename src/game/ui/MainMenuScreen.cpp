#include "MainMenuScreen.hpp"

#include "engine/utils/utils.hpp"
#include "Layout.hpp"
#include "ScreenManager.hpp"

#include <iostream>

using AppState = ScreenManager::AppState;

MainMenuScreen::MainMenuScreen(ScreenManager &screenManager)
    : AbstractScreen(screenManager)
    , highlightedInd_(0) {
    title_.setText("TETRIS")
        .setFont(&screenManager_.bigFont())
        .setPosition(engine::relative(0.5f, 0.25f))
        .setSize(layout::TITLE_SIZE)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);

    const char *names[] = {"PLAY", "SETTINGS", "HIGH SCORES", "ABOUT"};

    auto pos = layout::CENTER;

    for (size_t i = 0; i < btns_.size(); i++) {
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

void MainMenuScreen::update() {
}

void MainMenuScreen::render() {
    title_.draw();
    for (size_t i = 0; i < btns_.size(); i++) {
        btns_[i].setBorder(highlightedInd_ == i);
        btns_[i].draw();
    }
}

void MainMenuScreen::processInput() {
    engine::UserInput &userInput = engine::userInput();
    if (userInput.isKeyPressed(GLFW_KEY_UP)) {
        highlightedInd_ = std::max(0, highlightedInd_ - 1);
    } else if (userInput.isKeyPressed(GLFW_KEY_DOWN)) {
        highlightedInd_ = std::min((int)btns_.size() - 1, highlightedInd_ + 1);
    } else if (userInput.isKeyPressed(GLFW_KEY_ENTER)) {
        activate(highlightedInd_);
    }
}
void MainMenuScreen::activate(int index) {
    highlightedInd_ = 0;
    switch (index) {
        case 0:
            // PLAY button
            screenManager_.setState(AppState::GAME_MODE_MENU);
            break;
        case 1:
            // SETTINGS button
            screenManager_.setPreviousState(AppState::MAIN_MENU);
            screenManager_.setState(AppState::HOTKEY_MENU);
            break;
        case 2:
            // TOP RECORDS button
            screenManager_.setState(AppState::HIGH_SCORE_MENU);
            break;
        case 3:
            // ABOUT button
            screenManager_.setState(AppState::ABOUT);
            break;
    }
}

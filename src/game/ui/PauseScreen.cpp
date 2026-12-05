#include "PauseScreen.hpp"

#include "engine/utils/utils.hpp"
#include "game/core/Settings.hpp"
#include "ScreenManager.hpp"

#include <string>

using AppState = ScreenManager::AppState;

PauseScreen::PauseScreen(ScreenManager &screenManager)
    : OverlayScreen(screenManager)
    , pauseButtonTextureID_(0)
    , pauseIcon_(engine::Rectangle(&screenManager_.renderer()))
    , pauseText_(engine::Label(screenManager_.smallText())) {
    pauseButtonTextureID_ = screenManager_.renderer().loadTexture(
        screenManager_.resourcePath("res/textures/PauseButton.png").c_str());

    pauseIcon_.setPosition(PAUSE_BUTTON_POS)
        .setSize(glm::vec2(PAUSE_BUTTON_SIZE))
        .setTextureID(pauseButtonTextureID_);
    pauseText_
        .setPosition(engine::relative(0.5f, 0.5f) +
                     glm::vec2(0.0f, PAUSE_BUTTON_SIZE * 0.4f))
        .setSize(glm::vec2(PAUSE_BUTTON_SIZE / 2.5f))
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);
}

void PauseScreen::update() {
}

void PauseScreen::renderContent() {
    pauseIcon_.draw();
    pauseText_
        .setText(std::string("PRESS ") +
                 engine::UserInput::getKeyName(
                     settings().hotkey(HotkeyAction::PAUSE)) +
                 " TO RESUME")
        .draw();
}

void PauseScreen::processInput() {
    engine::UserInput &userInput = screenManager_.userInput();

    if (userInput.isKeyPressed(settings().hotkey(HotkeyAction::PAUSE))) {
        screenManager_.setState(AppState::COUNTDOWN);
    } else if (userInput.isKeyPressed(
                   settings().hotkey(HotkeyAction::OPEN_SETTINGS))) {
        screenManager_.setState(AppState::HOTKEY_MENU);
    } else if (userInput.isKeyPressed(
                   settings().hotkey(HotkeyAction::MAIN_MENU))) {
        screenManager_.gameScreen().restart();
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

#include "PauseScreen.hpp"

#include "engine/core/UserInput.hpp"
#include "game/core/Settings.hpp"
#include "Layout.hpp"
#include "ScreenManager.hpp"

#include <format>
#include <string>

using AppState = ScreenManager::AppState;

PauseScreen::PauseScreen(ScreenManager &screenManager)
    : OverlayScreen(screenManager)
    , pauseButtonTextureID_(0) {
    pauseButtonTextureID_ = engine::renderer().loadTexture(
        screenManager_.resourcePath("res/textures/PauseButton.png").c_str());

    pauseIcon_.setPosition(layout::CENTER)
        .setAnchor(engine::Object::AnchorPoint::BOTTOM_MIDDLE)
        .setSize(layout::OVERLAY_SIZE)
        .setTextureID(pauseButtonTextureID_);
    pauseText_.setFont(&screenManager_.smallFont())
        .setPosition(layout::CENTER +
                     glm::vec2(0.0f, layout::OVERLAY_SIZE * 0.4f))
        .setSize(layout::OVERLAY_SIZE / 2.5f)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);
}

void PauseScreen::update() {
}

void PauseScreen::renderContent() {
    pauseIcon_.draw();
    pauseText_
        .setText(
            std::format("PRESS {} TO RESUME",
                        engine::userInput().getHotkeyName(HotkeyAction::PAUSE)))
        .draw();
}

void PauseScreen::processInput() {
    engine::UserInput &userInput = engine::userInput();

    if (userInput.isHotkeyPressed(HotkeyAction::PAUSE)) {
        screenManager_.setState(AppState::COUNTDOWN);
    } else if (userInput.isHotkeyPressed(HotkeyAction::OPEN_SETTINGS)) {
        screenManager_.setState(AppState::HOTKEY_MENU);
    } else if (userInput.isHotkeyPressed(HotkeyAction::MAIN_MENU)) {
        screenManager_.gameScreen().restart();
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

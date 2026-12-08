#include "GameEndScreen.hpp"

#include "engine/core/UserInput.hpp"
#include "engine/utils/utils.hpp"
#include "game/core/Settings.hpp"
#include "Layout.hpp"
#include "ScreenManager.hpp"

#include <format>
#include <string>

using AppState = ScreenManager::AppState;

GameEndScreen::GameEndScreen(ScreenManager &screenManager)
    : OverlayScreen(screenManager) {
    title_.setFont(&screenManager_.bigFont())
        .setPosition(layout::CENTER -
                     glm::vec2(0.0f, layout::OVERLAY_SIZE * 0.5f))
        .setSize(layout::OVERLAY_SIZE * 1.5f)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER);
    restartText_.setFont(&screenManager_.smallFont())
        .setPosition(layout::CENTER +
                     glm::vec2(0.0f, layout::OVERLAY_SIZE * 0.2f))
        .setSize(layout::OVERLAY_SIZE / 2.5f)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);
}

void GameEndScreen::onEnter() {
    title_.setText(screenManager_.state() == AppState::YOU_WON ? "YOU WON"
                                                               : "GAME OVER");
}

void GameEndScreen::update() {
}

void GameEndScreen::renderContent() {
    std::string text =
        std::format("PRESS {} TO RESTART",
                    engine::userInput().getHotkeyName(HotkeyAction::RESTART));
    if (screenManager_.state() == AppState::YOU_WON) {
        text = engine::time2str(screenManager_.logic().getElapsedTime()) +
               "\n" + text;
    }

    title_.draw();
    restartText_.setText(text).draw();
}

void GameEndScreen::processInput() {
    engine::UserInput &userInput = engine::userInput();

    if (userInput.isHotkeyPressed(HotkeyAction::RESTART)) {
        screenManager_.gameScreen().restart();
    } else if (userInput.isHotkeyPressed(HotkeyAction::OPEN_SETTINGS)) {
        screenManager_.setState(AppState::HOTKEY_MENU);
    } else if (userInput.isHotkeyPressed(HotkeyAction::MAIN_MENU)) {
        screenManager_.gameScreen().restart();
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

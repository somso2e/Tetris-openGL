#include "GameEndScreen.hpp"

#include "engine/utils/utils.hpp"
#include "game/core/Settings.hpp"
#include "ScreenManager.hpp"

#include <string>

using AppState = ScreenManager::AppState;

GameEndScreen::GameEndScreen(ScreenManager &screenManager)
    : OverlayScreen(screenManager)
    , title_(engine::Label(screenManager_.bigText()))
    , restartText_(engine::Label(screenManager_.smallText())) {
    title_
        .setPosition(engine::relative(0.5f, 0.5f) -
                     glm::vec2(0.0f, PAUSE_BUTTON_SIZE * 0.5f))
        .setSize(glm::vec2(PAUSE_BUTTON_SIZE * 1.5f))
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER);
    restartText_
        .setPosition(engine::relative(0.5f, 0.5f) +
                     glm::vec2(0.0f, PAUSE_BUTTON_SIZE * 0.2f))
        .setSize(glm::vec2(PAUSE_BUTTON_SIZE / 2.5f))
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
    std::string text = std::string("PRESS ") +
                       engine::UserInput::getKeyName(
                           settings().hotkey(HotkeyAction::RESTART)) +
                       " TO RESTART";
    if (screenManager_.state() == AppState::YOU_WON) {
        text = engine::time2str(screenManager_.logic().getElapsedTime()) +
               "\n" + text;
    }

    title_.draw();
    restartText_.setText(text).draw();
}

void GameEndScreen::processInput() {
    engine::UserInput &userInput = screenManager_.userInput();

    if (userInput.isKeyPressed(settings().hotkey(HotkeyAction::RESTART))) {
        screenManager_.gameScreen().restart();
    } else if (userInput.isKeyPressed(
                   settings().hotkey(HotkeyAction::OPEN_SETTINGS))) {
        screenManager_.setState(AppState::HOTKEY_MENU);
    } else if (userInput.isKeyPressed(
                   settings().hotkey(HotkeyAction::MAIN_MENU))) {
        screenManager_.gameScreen().restart();
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

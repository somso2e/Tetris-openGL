#include "MainMenuScreen.hpp"

#include "engine/utils/utils.hpp"
#include "ScreenManager.hpp"

using AppState = ScreenManager::AppState;

MainMenuScreen::MainMenuScreen(ScreenManager &screenManager)
    : Screen(screenManager)
    , highlightedInd_(0)
    , title_(engine::Label(screenManager_.bigText()))
    , btns_({engine::LabeledBox(screenManager_.smallText()),
             engine::LabeledBox(screenManager_.smallText()),
             engine::LabeledBox(screenManager_.smallText()),
             engine::LabeledBox(screenManager_.smallText())}) {
    title_.setText("TETRIS")
        .setPosition(engine::relative(0.5f, 0.25f))
        .setSize(glm::vec2(engine::Renderer::WINDOW_HEIGHT / 4.0f))
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);

    const char *names[] = {"PLAY", "SETTINGS", "HIGH SCORES", "ABOUT"};

    static const auto size = engine::relative(1.0f / 3, 1.0f / 9);
    auto pos = engine::relative(0.5f, 0.5f);

    for (size_t i = 0; i < btns_.size(); i++) {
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

void MainMenuScreen::update() {
}

void MainMenuScreen::render() {
    title_.draw();
    for (size_t i = 0; i < btns_.size(); i++) {
        btns_[i].setBorderThickness(
            highlightedInd_ == static_cast<int>(i) ? 5.0f : 0.0f);
        btns_[i].draw();
    }
}

void MainMenuScreen::processInput() {
    engine::UserInput &userInput = screenManager_.userInput();

    if (userInput.isKeyPressed(GLFW_KEY_UP)) {
        if (highlightedInd_ > 0) {
            highlightedInd_--;
        }
    } else if (userInput.isKeyPressed(GLFW_KEY_DOWN)) {
        // total of 4 buttons on the main menu
        if (highlightedInd_ < 3) {
            highlightedInd_++;
        }
    } else if (userInput.isKeyPressed(GLFW_KEY_ENTER)) {
        switch (highlightedInd_) {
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
        highlightedInd_ = 0;
    }
}

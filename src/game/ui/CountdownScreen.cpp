#include "CountdownScreen.hpp"

#include "engine/utils/utils.hpp"
#include "ScreenManager.hpp"

using AppState = ScreenManager::AppState;

CountdownScreen::CountdownScreen(ScreenManager &screenManager)
    : OverlayScreen(screenManager)
    , countDownInd_(0)
    , countDownTimer_(0.0)
    , countDownText_(engine::Label(screenManager_.bigText())) {
    countDownText_.setPosition(engine::relative(0.5f, 0.5f))
        .setSize(glm::vec2(engine::Renderer::WINDOW_HEIGHT / 4.0f))
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);
}

void CountdownScreen::onEnter() {
    countDownInd_ = 0;
    countDownTimer_ = glfwGetTime();
}

void CountdownScreen::update() {
    const double timeNow = glfwGetTime();
    if (timeNow < countDownTimer_ + 1.0) {
        return;
    }
    if (countDownInd_ == 2) {
        screenManager_.setState(AppState::ACTIVE);
    } else {
        countDownInd_++;
        countDownTimer_ = timeNow;
    }
}

void CountdownScreen::processInput() {
}

void CountdownScreen::renderContent() {
    static const char *numbers[] = {"3", "2", "1"};
    countDownText_.setText(numbers[countDownInd_]).draw();
}

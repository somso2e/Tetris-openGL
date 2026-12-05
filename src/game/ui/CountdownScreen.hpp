#pragma once
#include "engine/core/Label.hpp"
#include "OverlayScreen.hpp"

// 3, 2, 1 before the game starts or resumes
class CountdownScreen final : public OverlayScreen {
public:
    explicit CountdownScreen(ScreenManager &screenManager);

    // Starts the countdown over from 3
    void onEnter() override;
    void update() override;
    void processInput() override;

private:
    void renderContent() override;

    // Index of the number shown, 0 is "3"
    int countDownInd_;
    // When the current number started showing
    double countDownTimer_;

    engine::Label countDownText_;
};

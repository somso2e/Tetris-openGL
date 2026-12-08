#pragma once
#include "engine/core/Label.hpp"
#include "OverlayScreen.hpp"

class CountdownScreen final : public OverlayScreen {
public:
    explicit CountdownScreen(ScreenManager &screenManager);

    void onEnter() override;
    void update() override;
    void processInput() override;

private:
    void renderContent() override;

    int countDownInd_;
    double countDownTimer_;

    engine::Label countDownText_;
};

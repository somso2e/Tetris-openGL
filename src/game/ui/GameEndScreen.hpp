#pragma once
#include "engine/core/Label.hpp"
#include "OverlayScreen.hpp"

class GameEndScreen final : public OverlayScreen {
public:
    explicit GameEndScreen(ScreenManager &screenManager);

    void onEnter() override;
    void update() override;
    void processInput() override;

private:
    void renderContent() override;

    engine::Label title_;
    engine::Label restartText_;
};

#pragma once
#include "engine/core/Label.hpp"
#include "OverlayScreen.hpp"

// GAME OVER or YOU WON, depending on the state it was entered with
class GameEndScreen final : public OverlayScreen {
public:
    explicit GameEndScreen(ScreenManager &screenManager);

    // Picks the title for the current state
    void onEnter() override;
    void update() override;
    void processInput() override;

private:
    void renderContent() override;

    engine::Label title_;
    engine::Label restartText_;
};

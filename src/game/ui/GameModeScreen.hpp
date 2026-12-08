#pragma once
#include "AbstractScreen.hpp"
#include "engine/core/LabeledBox.hpp"

#include <array>

class GameModeScreen final : public AbstractScreen {
public:
    explicit GameModeScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    void activate(int index);
    int highlightedInd_;

    std::array<engine::LabeledBox, 3> btns_;
};

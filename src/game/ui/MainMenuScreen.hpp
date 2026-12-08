#pragma once
#include "AbstractScreen.hpp"
#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"

#include <array>

class MainMenuScreen final : public AbstractScreen {
public:
    explicit MainMenuScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    void activate(int index);
    int highlightedInd_;

    engine::Label title_;
    std::array<engine::LabeledBox, 4> btns_;
};

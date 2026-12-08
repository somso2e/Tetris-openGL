#pragma once
#include "AbstractScreen.hpp"
#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"

class AboutScreen final : public AbstractScreen {
public:
    explicit AboutScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    engine::Label mainBody_;
    engine::LabeledBox backBtn_;
};

#pragma once
#include "engine/core/LabeledBox.hpp"
#include "Screen.hpp"

class GameModeScreen final : public Screen {
public:
    explicit GameModeScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    static constexpr glm::vec2 DEFAULT_FONT_SIZE =
        glm::vec2(engine::Renderer::WINDOW_HEIGHT / 20.0f);
    int highlightedInd_;

    std::array<engine::LabeledBox, 3> btns_;
};

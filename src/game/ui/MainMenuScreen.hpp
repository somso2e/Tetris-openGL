#pragma once
#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"
#include "engine/graphics/Renderer.hpp"
#include "Screen.hpp"

#include <array>

class MainMenuScreen final : public Screen {
public:
    explicit MainMenuScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    static constexpr glm::vec2 DEFAULT_FONT_SIZE =
        glm::vec2(engine::Renderer::WINDOW_HEIGHT / 20.0f);

    int highlightedInd_;

    engine::Label title_;
    std::array<engine::LabeledBox, 4> btns_;
};

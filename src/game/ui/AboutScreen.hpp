#pragma once
#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"
#include "engine/graphics/Renderer.hpp"
#include "Screen.hpp"

class AboutScreen final : public Screen {
public:
    explicit AboutScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    static constexpr glm::vec2 DEFAULT_FONT_SIZE =
        glm::vec2(engine::Renderer::WINDOW_HEIGHT / 20.0f);

    engine::Label mainBody_;
    engine::LabeledBox backBtn_;
};

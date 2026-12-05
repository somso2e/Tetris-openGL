#pragma once
#include "engine/core/Label.hpp"
#include "engine/core/Rectangle.hpp"
#include "OverlayScreen.hpp"

#include <glad/glad.h>
#include <glm/glm.hpp>

class PauseScreen final : public OverlayScreen {
public:
    explicit PauseScreen(ScreenManager &screenManager);

    void update() override;
    void processInput() override;

private:
    void renderContent() override;

    static constexpr glm::vec2 PAUSE_BUTTON_POS =
        glm::vec2(engine::Renderer::WINDOW_WIDTH / 2.0f,
                  engine::Renderer::WINDOW_HEIGHT / 2.0f) -
        glm::vec2(PAUSE_BUTTON_SIZE / 2.0f, PAUSE_BUTTON_SIZE);

    GLuint pauseButtonTextureID_;

    engine::Rectangle pauseIcon_;
    engine::Label pauseText_;
};

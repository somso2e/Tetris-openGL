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

    GLuint pauseButtonTextureID_;

    engine::Rectangle pauseIcon_;
    engine::Label pauseText_;
};

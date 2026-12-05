#pragma once
#include "engine/core/LabeledBox.hpp"
#include "engine/graphics/Renderer.hpp"
#include "Screen.hpp"

#include <glm/glm.hpp>

#include <array>
#include <vector>

class HighScoresScreen final : public Screen {
public:
    explicit HighScoresScreen(ScreenManager &screenManager);

    // Refreshes the score texts from the settings
    void update() override;
    void render() override;
    void processInput() override;

private:
    static constexpr glm::vec2 DEFAULT_FONT_SIZE =
        glm::vec2(engine::Renderer::WINDOW_HEIGHT / 20.0f);
    static constexpr auto MAX_VISIBLE_SETTINGS = 12;
    static constexpr glm::vec2 SETTINGS_BOX_SIZE =
        glm::vec2(engine::Renderer::WINDOW_HEIGHT / MAX_VISIBLE_SETTINGS * 7,
                  engine::Renderer::WINDOW_HEIGHT / MAX_VISIBLE_SETTINGS);
    static constexpr glm::vec2 SETTINGS_BOX_POS = glm::vec2(
        engine::Renderer::WINDOW_WIDTH / 2.0f - SETTINGS_BOX_SIZE.x, 0.0f);

    // One column per game mode: CLASSIC and 40 LINES
    static constexpr int N_GAME_MODES = 2;

    std::vector<engine::LabeledBox> headers_;
    std::array<std::vector<engine::LabeledBox>, N_GAME_MODES> scores_;
    engine::LabeledBox backBtn_;
};

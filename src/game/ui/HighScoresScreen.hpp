#pragma once
#include "AbstractScreen.hpp"
#include "engine/core/LabeledBox.hpp"
#include "engine/graphics/Renderer.hpp"

#include <glm/glm.hpp>

#include <array>
#include <vector>

class HighScoresScreen final : public AbstractScreen {
public:
    explicit HighScoresScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    static constexpr int N_GAME_MODES = 2;

    std::vector<engine::LabeledBox> headers_;
    std::array<std::vector<engine::LabeledBox>, N_GAME_MODES> scores_;
    engine::LabeledBox backBtn_;
};

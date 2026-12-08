#pragma once
#include "AbstractScreen.hpp"
#include "engine/core/Label.hpp"
#include "engine/core/Rectangle.hpp"
#include "engine/graphics/Renderer.hpp"
#include "game/core/Logic.hpp"
#include "game/core/Tetromino.hpp"

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <cstddef>

class GameScreen final : public AbstractScreen {
public:
    explicit GameScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

    void restart();

private:
    void updateMaps();
    void renderScoreBox();

    template <std::size_t size_x, std::size_t size_y>
    void drawGrid(const ColorGrid<size_x, size_y> &grid,
                  const glm::vec2 offset);

    // Sizes and compenents locations
    static constexpr float CELL_SIZE =
        engine::Renderer::WINDOW_HEIGHT / Logic::MAP_ROWS;

    static constexpr glm::vec2 MAIN_MAP_POS = glm::vec2(
        (engine::Renderer::WINDOW_WIDTH - CELL_SIZE * Logic::MAP_COLUMNS) / 2,
        0.0f);

    static constexpr glm::vec2 HELD_TETROMINO_POS =
        glm::vec2((MAIN_MAP_POS.x - 4 * CELL_SIZE) / 2,
                  (engine::Renderer::WINDOW_HEIGHT -
                   Logic::N_NEXT_TETROMINOES * 3 * CELL_SIZE) /
                      2);

    static constexpr glm::vec2 NEXT_TETROMINOES_POS = glm::vec2(
        HELD_TETROMINO_POS.x + MAIN_MAP_POS.x + Logic::MAP_COLUMNS * CELL_SIZE,
        HELD_TETROMINO_POS.y);

    static constexpr glm::vec2 SCORE_WINDOW_POS = glm::vec2(
        HELD_TETROMINO_POS.x,
        engine::Renderer::WINDOW_HEIGHT - HELD_TETROMINO_POS.y - 4 * CELL_SIZE);

    // Textures
    GLuint emptyCellTextureID_;
    GLuint gridTextureID_;

    // Maps
    ColorGrid<Logic::MAP_COLUMNS, Logic::MAP_ROWS> displayMap_;
    ColorGrid<4, Logic::N_NEXT_TETROMINOES * 3> nextPiecesMap_;
    ColorGrid<4, 4> heldPieceMap_;

    engine::Rectangle cell_;

    // Score box
    engine::Rectangle scoreBox_;
    engine::Label scoreText_;
    engine::Label linesText_;
    engine::Label timeText_;
};

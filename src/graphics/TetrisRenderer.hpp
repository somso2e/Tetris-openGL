#pragma once
#include "core/TetrisLogic.hpp"
#include "engine/renderer.hpp"

using namespace core;
class TetrisRenderer {
    friend class GameUI;

public:
    TetrisRenderer();
    ~TetrisRenderer();

    void setup();
    void shutdown();
    void render(const TetrisLogic &logic);

    Renderer *getRenderer() const {
        return m_Renderer.get();
    }

private:
    template <std::size_t size_x, std::size_t size_y>
    void drawGrid(const ColorGrid<size_x, size_y> &grid,
                  const glm::vec2 offset);

    std::unique_ptr<Renderer> m_Renderer;
    std::unique_ptr<Text> m_SmallText;
    std::unique_ptr<Text> m_BigText;

    GLuint m_EmptyCellTextureId;
    GLuint m_GridTextureId;

    static constexpr float CELL_SIZE = WINDOW_HEIGHT / TetrisLogic::MAP_ROWS;

    static constexpr glm::vec2 MAIN_MAP_COORDS = glm::vec2(
        (WINDOW_WIDTH - CELL_SIZE * TetrisLogic::MAP_COLUMNS) / 2, 0.0f);

    static constexpr glm::vec2 HELD_TETROMINO_COORDS = glm::vec2(
        (MAIN_MAP_COORDS.x - 4 * CELL_SIZE) / 2,
        (WINDOW_HEIGHT - TetrisLogic::N_NEXT_TETROMINOES * 3 * CELL_SIZE) / 2);

    static constexpr glm::vec2 NEXT_TETROMINOES_COORDS =
        glm::vec2(HELD_TETROMINO_COORDS.x + MAIN_MAP_COORDS.x +
                      TetrisLogic::MAP_COLUMNS * CELL_SIZE,
                  HELD_TETROMINO_COORDS.y);

    static constexpr glm::vec2 SCORE_WINDOW_COORDS =
        glm::vec2(HELD_TETROMINO_COORDS.x,
                  WINDOW_HEIGHT - HELD_TETROMINO_COORDS.y - 4 * CELL_SIZE);
};

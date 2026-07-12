#include "TetrisRenderer.hpp"

#include "utils.hpp"

#include <string>

TetrisRenderer::TetrisRenderer() = default;

TetrisRenderer::~TetrisRenderer() = default;

void TetrisRenderer::shutdown() {
    m_Renderer->shutdown();
}

void TetrisRenderer::setup() {
    m_Renderer = std::make_unique<Renderer>();
    m_EmptyCellTextureId =
        m_Renderer->loadTexture(utils::getResource("textures/EmptyCell.png"));
    m_GridTextureId =
        m_Renderer->loadTexture(utils::getResource("textures/Grid.png"));

    m_SmallText = std::make_unique<Text>(
        m_Renderer.get(),
        utils::getResource("fonts/SourceCodePro-Regular.ttf").c_str(), 128);
    m_BigText = std::make_unique<Text>(
        m_Renderer.get(),
        utils::getResource("fonts/SourceCodePro-Regular.ttf").c_str(), 400);
}

template <std::size_t size_x, std::size_t size_y>
void TetrisRenderer::drawGrid(const core::ColorGrid<size_x, size_y> &grid,
                              const glm::vec2 offset) {
    for (int j = 0; j < (int)grid.at(0).size(); j++) {
        for (int i = 0; i < (int)grid.size(); i++) {
            if (grid.at(i).at(j) == core::Color::EMPTY) {
                m_Renderer->drawQuad(
                    glm::vec2(i * CELL_SIZE, j * CELL_SIZE) + offset,
                    glm::vec2(CELL_SIZE), core::Color::WHITE, m_GridTextureId);
            } else {
                m_Renderer->drawQuad(
                    glm::vec2(i * CELL_SIZE, j * CELL_SIZE) + offset,
                    glm::vec2(CELL_SIZE), grid.at(i).at(j),
                    m_EmptyCellTextureId);
            }
        }
    }
}

void TetrisRenderer::render(const core::TetrisLogic &logic) {
    if (!m_Renderer) {
        utils::log("ERROR: Renderer was not setup!");
    }

    drawGrid(logic.getDisplayMap(), MAIN_MAP_COORDS);

    // Draw next queue
    core::ColorGrid<4, core::TetrisLogic::N_NEXT_TETROMINOES * 3> nextPieces{
        {core::Color::EMPTY}};

    auto nextQ = logic.getNextQueue();
    for (unsigned int i = 0; i < core::TetrisLogic::N_NEXT_TETROMINOES; i++) {
        for (const auto &block : nextQ.at(i).blocks) {
            core::Point pos = block + core::Point(1, 1 + 3 * i);
            nextPieces.at(pos.x).at(pos.y) = nextQ.at(i).color;
        }
    }
    drawGrid(nextPieces, NEXT_TETROMINOES_COORDS);

    // Draw held piece
    core::ColorGrid<4, 4> heldPiece{{core::Color::EMPTY}};

    if (!logic.isFirstSwap()) {
        auto type = logic.getHeldTetrominoType();
        auto heldT = logic.getTetrominoTemplate(type);

        for (const auto &block : heldT.blocks) {
            core::Point pos = block + core::Point(1, 1);
            heldPiece.at(pos.x).at(pos.y) = heldT.color;
        }
    }
    drawGrid(heldPiece, HELD_TETROMINO_COORDS);
}

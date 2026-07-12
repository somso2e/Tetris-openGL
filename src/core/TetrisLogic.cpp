#include "TetrisLogic.hpp"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <random>

namespace core {

const std::vector<Tetromino> TETROMINOES{
    Tetromino{{{Point(-1, 0), Point(0, 0), Point(1, 0), Point(2, 0)}},
              Color::CYAN,
              TetrominoType::I,
              Point(4, 1)},
    Tetromino{{{Point(0, -1), Point(1, -1), Point(0, 0), Point(1, 0)}},
              Color::YELLOW,
              TetrominoType::O,
              Point(4, 1)},
    Tetromino{{{Point(-1, -1), Point(-1, 0), Point(0, 0), Point(1, 0)}},
              Color::BLUE,
              TetrominoType::J,
              Point(4, 1)},
    Tetromino{{{Point(1, -1), Point(-1, 0), Point(0, 0), Point(1, 0)}},
              Color::ORANGE,
              TetrominoType::L,
              Point(4, 1)},
    Tetromino{{{Point(0, -1), Point(-1, 0), Point(0, 0), Point(1, 0)}},
              Color::MAGENTA,
              TetrominoType::T,
              Point(4, 1)},
    Tetromino{{{Point(0, -1), Point(1, -1), Point(-1, 0), Point(0, 0)}},
              Color::GREEN,
              TetrominoType::S,
              Point(4, 1)},
    Tetromino{{{Point(-1, -1), Point(0, -1), Point(0, 0), Point(1, 0)}},
              Color::RED,
              TetrominoType::Z,
              Point(4, 1)},
};

TetrisLogic::TetrisLogic() {
    initMembers();
}

void TetrisLogic::initMembers() {
    for (auto &col : m_Map) {
        col.fill(Color::EMPTY);
    }
    for (auto &col : m_DisplayMap) {
        col.fill(Color::EMPTY);
    }

    m_FallTimer = 0.0;
    m_LockDownTimer = 0.0;
    m_FallSpeed = 1.0;
    m_NextQueue = {};
    m_CanSwap = true;
    m_FirstSwap = true;
    m_GeneratedBag = {0, 1, 2, 3, 4, 5, 6};
    m_BagIndex = 7;
    m_Score = 0;
    m_Level = 1;
    m_TotalLinesCleared = 0;
    m_State = GameState::ACTIVE;
    m_ElapsedTime = 0.0;

    for (auto &col : m_BoolDisplayMap)
        col.fill(false);
    for (auto &col : m_BoolMap)
        col.fill(false);

    for (auto &tetromino : m_NextQueue) {
        tetromino = generateTetromino();
    }
    m_ActiveTetromino = generateTetromino();
    m_PreviousTetromino = m_ActiveTetromino;
}

void TetrisLogic::start() {
    initMembers();
    m_State = GameState::ACTIVE;
}

void TetrisLogic::update(double dt) {
    if (m_State != GameState::ACTIVE)
        return;

    m_ElapsedTime += dt;
    m_FallTimer += dt;
    m_LockDownTimer += dt;

    if (m_FallTimer >= m_FallSpeed) {
        if (!moveTetromino(m_ActiveTetromino, Movement::DOWN)) {
            if (m_LockDownTimer >= m_LockDownTimeout) {
                m_ActiveTetromino.placed = true;
            }
        }
        m_FallTimer = 0.0;
    }

    if (m_PreviousTetromino.pos != m_ActiveTetromino.pos ||
        m_PreviousTetromino.rotation != m_ActiveTetromino.rotation) {
        m_LockDownTimer = 0.0;
    }
    m_PreviousTetromino = m_ActiveTetromino;

    uint8_t linesCleared = 0;
    for (unsigned int j = 0; j < MAP_ROWS; j++) {
        int occupiedCells = 0;
        for (unsigned int i = 0; i < MAP_COLUMNS; i++) {
            if (m_Map.at(i).at(j) != Color::EMPTY)
                occupiedCells++;
        }
        if (occupiedCells == MAP_COLUMNS) {
            linesCleared++;
            for (unsigned int j2 = j; 0 < j2; j2--) {
                for (unsigned int i = 0; i < MAP_COLUMNS; i++) {
                    m_Map.at(i).at(j2) = m_Map.at(i).at(j2 - 1);
                }
            }
            for (unsigned int i = 0; i < MAP_COLUMNS; i++) {
                m_Map.at(i).at(0) = Color::EMPTY;
            }
        }
    }

    m_TotalLinesCleared += linesCleared;
    m_Level = (uint32_t)m_TotalLinesCleared / 10 + 1;
    if (m_Level > 25)
        m_Level = 25;

    m_FallSpeed = std::pow(0.8 - (m_Level - 1) * 0.007, m_Level - 1);
    const uint32_t LINES_CLEARED_SCORES[5] = {0, 40, 100, 300, 1200};
    m_Score += m_Level * LINES_CLEARED_SCORES[linesCleared];

    if (m_GameMode == GameMode::FOURTY_LINES && m_TotalLinesCleared >= 40) {
        m_State = GameState::YOU_WON;
    }

    if (m_ActiveTetromino.placed) {
        m_FallTimer = 0.0;
        m_CanSwap = true;
        for (auto const &piece : m_ActiveTetromino.blocks) {
            Point blocks = piece + m_ActiveTetromino.pos;
            if (blocks.x < MAP_COLUMNS && blocks.y < MAP_ROWS) {
                m_Map.at(blocks.x).at(blocks.y) = m_ActiveTetromino.color;
            }
        }

        m_ActiveTetromino = m_NextQueue.at(0);
        for (auto i = 0; i < 4; i++) {
            m_NextQueue.at(i) = m_NextQueue.at(i + 1);
        }
        m_NextQueue.at(4) = generateTetromino();

        if (hasCollied(m_ActiveTetromino)) {
            m_State = GameState::GAME_OVER;
        }
    }

    m_DisplayMap = m_Map;
    auto ghost = m_ActiveTetromino;
    while (moveTetromino(ghost, Movement::DOWN))
        ;
    for (const auto &block : ghost.blocks) {
        Point pos = block + ghost.pos;
        if (pos.x < MAP_COLUMNS && pos.y < MAP_ROWS) {
            m_DisplayMap.at(pos.x).at(pos.y) = Color::GRAY;
        }
    }

    for (auto const &block : m_ActiveTetromino.blocks) {
        Point pos = block + m_ActiveTetromino.pos;
        if (pos.x < MAP_COLUMNS && pos.y < MAP_ROWS) {
            m_DisplayMap.at(pos.x).at(pos.y) = m_ActiveTetromino.color;
        }
    }

    for (unsigned int y = 0; y < MAP_ROWS; y++) {
        for (unsigned int x = 0; x < MAP_COLUMNS; x++) {
            m_BoolDisplayMap.at(x).at(y) =
                (m_DisplayMap.at(x).at(y) != Color::EMPTY &&
                 m_DisplayMap.at(x).at(y) != Color::GRAY);
            m_BoolMap.at(x).at(y) = (m_Map.at(x).at(y) != Color::EMPTY &&
                                     m_Map.at(x).at(y) != Color::GRAY);
        }
    }
}

void TetrisLogic::processInput(Movement movement) {
    if (m_State != GameState::ACTIVE)
        return;

    if (movement == Movement::SWAP) {
        swapTetromino();
    } else if (movement == Movement::HARD_DROP) {
        while (moveTetromino(m_ActiveTetromino, Movement::DOWN))
            ;
        m_ActiveTetromino.placed = true;
        m_LockDownTimer = m_LockDownTimeout;
    } else {
        moveTetromino(m_ActiveTetromino, movement);
    }
}

bool TetrisLogic::hasCollied(Tetromino tetromino) {
    for (auto const &piece : tetromino.blocks) {
        Point blocks = piece + tetromino.pos;
        if ((blocks.x) >= MAP_COLUMNS || (blocks.y) >= MAP_ROWS ||
            m_Map.at(blocks.x).at(blocks.y) != Color::EMPTY) {
            return true;
        }
    }
    return false;
}

const Tetromino &TetrisLogic::getTetrominoTemplate(TetrominoType type) const {
    return TETROMINOES.at((int)type);
}

Tetromino TetrisLogic::generateTetromino() {
    if (m_BagIndex == 7) {
        m_BagIndex = 0;
        std::mt19937 generator(
            seededMode ? seed++ : static_cast<unsigned int>(time(NULL)));
        m_GeneratedBag = {0, 1, 2, 3, 4, 5, 6};
        std::shuffle(m_GeneratedBag.begin(), m_GeneratedBag.end(), generator);
    }
    return TETROMINOES.at(m_GeneratedBag.at(m_BagIndex++));
}

bool TetrisLogic::moveTetromino(Tetromino &tetromino, Movement movement) {
    // NOLINTNEXTLINE
    static const std::vector<std::array<Point, 5>> OFFSETS_JLSTZ{
        {{Point(0, 0), Point(0, 0), Point(0, 0), Point(0, 0), Point(0, 0)},
         {Point(0, 0), Point(+1, 0), Point(+1, +1), Point(0, -2),
          Point(+1, -2)},
         {Point(0, 0), Point(0, 0), Point(0, 0), Point(0, 0), Point(0, 0)},
         {Point(0, 0), Point(-1, 0), Point(-1, 1), Point(0, -2),
          Point(-1, -2)}}};
    // NOLINTNEXTLINE
    static const std::vector<std::array<Point, 5>> OFFSETS_I{
        {{Point(0, 0), Point(-1, 0), Point(+2, 0), Point(-1, 0), Point(+2, 0)},
         {Point(-1, 0), Point(0, 0), Point(0, 0), Point(0, -1), Point(0, +2)},
         {Point(-1, -1), Point(+1, -1), Point(-2, -1), Point(+1, 0),
          Point(-2, 0)},
         {Point(0, -1), Point(0, -1), Point(0, -1), Point(0, -1),
          Point(0, +2)}}};

    Tetromino original = tetromino;
    switch (movement) {
        case Movement::RIGHT:
            tetromino.pos.x++;
            break;
        case Movement::LEFT:
            tetromino.pos.x--;
            break;
        case Movement::DOWN:
            tetromino.pos.y++;
            break;
        default:
            if (tetromino.type != TetrominoType::O) {
                switch (movement) {
                    case Movement::ROTATE_R:
                        tetromino.rotation = (++tetromino.rotation % 4 + 4) % 4;
                        for (auto &piece : tetromino.blocks)
                            piece = Point(-piece.y, +piece.x);
                        break;
                    case Movement::ROTATE_L:
                        tetromino.rotation = (--tetromino.rotation % 4 + 4) % 4;
                        for (auto &piece : tetromino.blocks)
                            piece = Point(+piece.y, -piece.x);
                        break;
                    case Movement::ROTATE2:
                        tetromino.rotation =
                            ((tetromino.rotation += 2) % 4 + 4) % 4;
                        for (auto &piece : tetromino.blocks)
                            piece = Point(-piece.x, -piece.y);
                        break;
                    default:
                        break;
                }
                auto &offsetArray = tetromino.type == TetrominoType::I
                                        ? OFFSETS_I
                                        : OFFSETS_JLSTZ;
                for (int i = 0; i < 5; i++) {
                    auto offset = offsetArray.at(original.rotation).at(i) -
                                  offsetArray.at(tetromino.rotation).at(i);
                    tetromino.pos = original.pos + offset;
                    if (!hasCollied(tetromino))
                        return true;
                }
            }
    }

    if (hasCollied(tetromino)) {
        tetromino = original;
        return false;
    }
    return true;
}

void TetrisLogic::swapTetromino() {
    if (m_CanSwap) {
        if (m_FirstSwap) {
            m_HeldTetrominoType = m_ActiveTetromino.type;
            m_ActiveTetromino = m_NextQueue.at(0);
            for (auto i = 0; i < 4; i++)
                m_NextQueue.at(i) = m_NextQueue.at(i + 1);
            m_NextQueue.at(4) = generateTetromino();
            m_FirstSwap = false;
            m_CanSwap = false;
        } else {
            auto original = m_ActiveTetromino.type;
            m_ActiveTetromino = TETROMINOES.at(m_HeldTetrominoType);
            m_HeldTetrominoType = original;
            m_CanSwap = false;
        }
    }
}

}  // namespace core

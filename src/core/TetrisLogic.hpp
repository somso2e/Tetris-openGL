#pragma once

#include "Tetromino.hpp"

#include <array>
#include <cstdint>

namespace core {

enum class GameState { ACTIVE, GAME_OVER, YOU_WON };

enum class GameMode { CLASSIC, FOURTY_LINES };

enum class Movement {
    RIGHT,
    LEFT,
    DOWN,
    ROTATE_R,
    ROTATE_L,
    ROTATE2,
    HARD_DROP,
    SWAP
};

class TetrisLogic {
public:
    static const unsigned int MAP_COLUMNS = 10;
    static const unsigned int MAP_ROWS = 20;
    static const unsigned int N_NEXT_TETROMINOES = 5;

    using ColorMap = core::ColorGrid<MAP_COLUMNS, MAP_ROWS>;
    using BoolMap = core::Grid<MAP_COLUMNS, MAP_ROWS, bool>;

    TetrisLogic();

    void initMembers();
    void start();
    void restart();
    void update(double dt);
    void processInput(Movement movement);

    bool isGameOver() const {
        return m_State == GameState::GAME_OVER;
    }

    // Getters for rendering/AI
    const ColorMap &getMap() const {
        return m_Map;
    }
    const ColorMap &getDisplayMap() const {
        return m_DisplayMap;
    }
    const BoolMap &getBoolMap() const {
        return m_BoolMap;
    }
    const BoolMap &getBoolDisplayMap() const {
        return m_BoolDisplayMap;
    }

    const Tetromino &getActiveTetromino() const {
        return m_ActiveTetromino;
    }
    const std::array<Tetromino, N_NEXT_TETROMINOES> &getNextQueue() const {
        return m_NextQueue;
    }
    TetrominoType getHeldTetrominoType() const {
        return m_HeldTetrominoType;
    }
    bool isFirstSwap() const {
        return m_FirstSwap;
    }

    uint32_t getScore() const {
        return m_Score;
    }
    uint32_t getLevel() const {
        return m_Level;
    }
    uint32_t getTotalLinesCleared() const {
        return m_TotalLinesCleared;
    }
    GameState getState() const {
        return m_State;
    }
    double getElapsedTime() const {
        return m_ElapsedTime;
    }
    GameMode getGameMode() const {
        return m_GameMode;
    }

    const Tetromino &getTetrominoTemplate(TetrominoType type) const;

    void setGameMode(GameMode mode) {
        m_GameMode = mode;
    }

    bool seededMode = false;
    unsigned int seed = 0;

private:
    friend class TetrisLogicTest;
    bool hasCollied(Tetromino tetromino);
    Tetromino generateTetromino();
    bool moveTetromino(Tetromino &tetromino, Movement movement);
    void swapTetromino();

    ColorMap m_Map{{{Color::EMPTY}}};
    ColorMap m_DisplayMap{{{Color::EMPTY}}};
    BoolMap m_BoolMap{{{false}}};
    BoolMap m_BoolDisplayMap{{{false}}};

    GameState m_State = GameState::ACTIVE;
    GameMode m_GameMode = GameMode::CLASSIC;

    Tetromino m_ActiveTetromino;
    Tetromino m_PreviousTetromino;
    std::array<Tetromino, N_NEXT_TETROMINOES> m_NextQueue{};

    std::array<int, 7> m_GeneratedBag;
    unsigned int m_BagIndex;

    bool m_CanSwap, m_FirstSwap;
    TetrominoType m_HeldTetrominoType;

    double m_FallTimer;
    double m_LockDownTimer;
    double m_FallSpeed{};
    double m_LockDownTimeout = 0.5;
    double m_ElapsedTime;

    uint32_t m_Score;
    uint32_t m_Level;
    uint32_t m_TotalLinesCleared;
};

}  // namespace core

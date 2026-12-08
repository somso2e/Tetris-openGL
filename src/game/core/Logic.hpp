#pragma once
#include "Tetromino.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <random>

class Logic final {
public:
    Logic();

    enum class GameMode { CLASSIC, FOURTY_LINES };
    enum class Status { PLAYING, GAME_OVER, YOU_WON };
    enum class Movement { RIGHT, LEFT, DOWN, ROTATE_R, ROTATE_L, ROTATE_2 };
    enum class Action {
        MOVE_RIGHT,
        MOVE_LEFT,
        SOFT_DROP,
        HARD_DROP,
        ROTATE_R,
        ROTATE_L,
        ROTATE_180,
        SWAP,
    };

    static const uint32_t MAP_COLUMNS = 10;
    static const uint32_t MAP_ROWS = 20;
    static const uint32_t N_NEXT_TETROMINOES = 5;

    using ColorMap = ColorGrid<MAP_COLUMNS, MAP_ROWS>;

    void reset();
    void update(double deltaTime);
    void input(Action action);
    void setGameMode(GameMode gameMode);
    void setSeed(unsigned int seed);

    bool hasCollied(Tetromino tetromino) const;
    Tetromino generateTetromino();
    bool moveTetromino(Tetromino &tetromino, Movement movement) const;
    void swapTetromino();

    Status getStatus() const;
    GameMode getGameMode() const;
    const ColorMap &getMap() const;
    const Tetromino &getActiveTetromino() const;
    Tetromino getGhost() const;
    const std::array<Tetromino, N_NEXT_TETROMINOES> &getNextQueue() const;
    std::optional<Tetromino> getHeldTetromino() const;
    double getElapsedTime() const;
    uint32_t getScore() const;
    uint32_t getLevel() const;
    uint32_t getTotalLinesCleared() const;

private:
    const double LOCK_DOWN_TIMEOUT = 0.5;

    ColorMap map_;

    GameMode gameMode_;
    Status status_;

    Tetromino activeTetromino_;
    Tetromino previousTetromino_;
    std::array<Tetromino, N_NEXT_TETROMINOES> nextQueue_{};

    std::array<int, 7> generatedBag_;
    std::mt19937 generator_;
    unsigned int bagIndex_;

    bool canSwap_, firstSwap_;
    TetrominoType heldTetrominoType_;

    double fallTimer_;
    double lockDownTimer_;
    double fallSpeed_{};

    double elapsedTime_;

    uint32_t score_;
    uint32_t level_;
    uint32_t totalLinesCleared_;
};

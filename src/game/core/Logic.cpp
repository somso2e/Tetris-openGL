#include "Logic.hpp"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <random>

Logic::Logic()
    : map_{}
    , gameMode_(GameMode::CLASSIC)
    , status_(Status::PLAYING)
    , activeTetromino_{}
    , previousTetromino_{}
    , generatedBag_{0, 1, 2, 3, 4, 5, 6}
    , generator_(std::random_device{}())
    , bagIndex_(7)
    , canSwap_(true)
    , firstSwap_(true)
    , heldTetrominoType_(TetrominoType::I)
    , fallTimer_(0.0)
    , lockDownTimer_(0.0)
    , fallSpeed_(1.0)
    , elapsedTime_(0.0)
    , score_(0)
    , level_(1)
    , totalLinesCleared_(0) {
}

void Logic::reset() {
    for (auto &column : map_) {
        column.fill(Color::EMPTY);
    }

    status_ = Status::PLAYING;

    fallTimer_ = 0.0;
    lockDownTimer_ = 0.0;

    // Initial piece falling speed
    fallSpeed_ = 1.0;  // sec

    nextQueue_ = {};

    canSwap_ = true;
    firstSwap_ = true;

    generatedBag_ = {0, 1, 2, 3, 4, 5, 6};
    bagIndex_ = 7;

    score_ = 0;
    level_ = 1;
    totalLinesCleared_ = 0;

    elapsedTime_ = 0.0;

    // Generate 5 Tetrominos and put them in the next queue
    for (auto &tetromino : nextQueue_) {
        tetromino = generateTetromino();
    }
    activeTetromino_ = generateTetromino();
    previousTetromino_ = activeTetromino_;
}

void Logic::update(double deltaTime) {
    elapsedTime_ += deltaTime;
    fallTimer_ += deltaTime;
    lockDownTimer_ += deltaTime;

    // Move the active tetromino down if piece hasnt moved for "fallSpeed_"
    // seconds.
    if (fallTimer_ >= fallSpeed_) {
        if (!moveTetromino(activeTetromino_, Movement::DOWN)) {
            if (lockDownTimer_ >= LOCK_DOWN_TIMEOUT) {
                activeTetromino_.placed = true;
            }
        }
        fallTimer_ = 0.0;
    }
    // Check if the tetromino has changed
    if (previousTetromino_.pos != activeTetromino_.pos ||
        previousTetromino_.rotation != activeTetromino_.rotation) {
        lockDownTimer_ = 0.0;
    }
    previousTetromino_ = activeTetromino_;

    // Check for full rows
    uint8_t linesCleared = 0;
    for (uint32_t j = 0; j < MAP_ROWS; j++) {
        uint32_t occupiedCells = 0;
        for (uint32_t i = 0; i < MAP_COLUMNS; i++) {
            if (map_.at(i).at(j) != Color::EMPTY) {
                occupiedCells++;
            }
        }
        // shift rows down
        if (occupiedCells == MAP_COLUMNS) {
            linesCleared++;
            for (uint32_t j2 = j; 0 < j2; j2--) {
                for (uint32_t i = 0; i < MAP_COLUMNS; i++) {
                    map_.at(i).at(j2) = map_.at(i).at(j2 - 1);
                }
            }
            for (uint32_t i = 0; i < MAP_COLUMNS; i++) {
                map_.at(i).at(0) = Color::EMPTY;
            }
        }
    }

    // Calculate score and level
    totalLinesCleared_ += linesCleared;
    level_ = totalLinesCleared_ / 10 + 1;
    if (level_ > 25) {
        level_ = 25;
    }
    // Change falling speed based on the level
    fallSpeed_ = std::pow(0.8 - (level_ - 1) * 0.007, level_ - 1);
    const uint32_t linesClearedScores[5] = {0, 40, 100, 300, 1200};
    score_ += level_ * (linesClearedScores[linesCleared]);

    if (gameMode_ == GameMode::FOURTY_LINES) {
        if (totalLinesCleared_ >= 40) {
            status_ = Status::YOU_WON;
        }
        // Game over if reached 100 minutes
        if (elapsedTime_ >= 5999.0) {
            status_ = Status::GAME_OVER;
        }
    }

    // If previous tetromino was placed generate a new one
    if (activeTetromino_.placed) {
        fallTimer_ = 0.0;
        canSwap_ = true;
        // Permenantly append the active Tetromino to the map
        for (auto const &piece : activeTetromino_.blocks) {
            Point blocks = piece + activeTetromino_.pos;
            map_.at(blocks.x).at(blocks.y) = activeTetromino_.color;
        }
        // shift next queue by one
        activeTetromino_ = nextQueue_.at(0);
        for (uint32_t i = 0; i < N_NEXT_TETROMINOES - 1; i++) {
            nextQueue_.at(i) = nextQueue_.at(i + 1);
        }
        nextQueue_.at(N_NEXT_TETROMINOES - 1) = generateTetromino();

        // If the new tetromino has collied, game is over
        if (hasCollied(activeTetromino_)) {
            status_ = Status::GAME_OVER;
        }
    }
}

void Logic::input(Action action) {
    switch (action) {
        using enum Action;
        case MOVE_RIGHT:
            moveTetromino(activeTetromino_, Movement::RIGHT);
            break;
        case MOVE_LEFT:
            moveTetromino(activeTetromino_, Movement::LEFT);
            break;
        case SOFT_DROP:
            if (moveTetromino(activeTetromino_, Movement::DOWN)) {
                score_ += 1;
            }
            break;
        case HARD_DROP:
            while (moveTetromino(activeTetromino_, Movement::DOWN)) {
                score_ += 2;
            }
            activeTetromino_.placed = true;
            break;
        case ROTATE_R:
            moveTetromino(activeTetromino_, Movement::ROTATE_R);
            break;
        case ROTATE_L:
            moveTetromino(activeTetromino_, Movement::ROTATE_L);
            break;
        case ROTATE_180:
            moveTetromino(activeTetromino_, Movement::ROTATE_2);
            break;
        case SWAP:
            swapTetromino();
            break;
    }
}

void Logic::setGameMode(GameMode gameMode) {
    gameMode_ = gameMode;
}

void Logic::setSeed(unsigned int seed) {
    generator_.seed(seed);
}

bool Logic::hasCollied(Tetromino tetromino) const {
    for (auto const &piece : tetromino.blocks) {
        Point blocks = piece + tetromino.pos;
        // If x and y coords are out of bound
        // or if the cell in the map is a color other than gray AKA it's
        // occupied
        if ((blocks.x) >= MAP_COLUMNS || (blocks.y) >= MAP_ROWS ||
            (blocks.x) < 0 || (blocks.y) < 0 ||
            map_.at(blocks.x).at(blocks.y) != Color::EMPTY) {
            return true;
        }
    }
    return false;
}

Tetromino Logic::generateTetromino() {
    if (bagIndex_ == 7) {
        bagIndex_ = 0;
        generatedBag_ = {0, 1, 2, 3, 4, 5, 6};
        std::shuffle(generatedBag_.begin(), generatedBag_.end(), generator_);
    }
    return TETROMINOES.at(generatedBag_.at(bagIndex_++));
}

bool Logic::moveTetromino(Tetromino &tetromino, Movement movement) const {
    // Offsets applied when rotating tetrominoes based on the official "Super
    // Rotation System" Offsets for J, L, S, T and Z Tetrominoes
    static const std::vector<std::array<Point, 5>> OFFSETS_JLSTZ{{
        {Point(0, 0), Point(0, 0), Point(0, 0), Point(0, 0),
         Point(0, 0)},  // Rotation state 0
        {Point(0, 0), Point(+1, 0), Point(+1, +1), Point(0, -2),
         Point(+1, -2)},  // Rotation state R
        {Point(0, 0), Point(0, 0), Point(0, 0), Point(0, 0),
         Point(0, 0)},  // Rotation state 2
        {Point(0, 0), Point(-1, 0), Point(-1, 1), Point(0, -2),
         Point(-1, -2)}  // Rotation state L
    }};
    // Offsets for I Tetromino

    static const std::vector<std::array<Point, 5>> OFFSETS_I{{
        {Point(0, 0), Point(-1, 0), Point(+2, 0), Point(-1, 0),
         Point(+2, 0)},  // Rotation state 0
        {Point(-1, 0), Point(0, 0), Point(0, 0), Point(0, -1),
         Point(0, +2)},  // Rotation state R
        {Point(-1, -1), Point(+1, -1), Point(-2, -1), Point(+1, 0),
         Point(-2, 0)},  // Rotation state 2
        {Point(0, -1), Point(0, -1), Point(0, -1), Point(0, -1),
         Point(0, +2)}  // Rotation state L
    }};

    Tetromino original = tetromino;
    switch (movement) {
        using enum TetrominoType;
        using enum Movement;
        case RIGHT:
            tetromino.pos.x++;
            break;

        case LEFT:
            tetromino.pos.x--;
            break;

        case DOWN:
            tetromino.pos.y++;
            break;
        default:
            if (tetromino.type != O) {
                switch (movement) {
                    case ROTATE_R:
                        tetromino.rotation = (++tetromino.rotation % 4 + 4) % 4;
                        for (auto &piece : tetromino.blocks) {
                            piece = Point(-piece.y, +piece.x);
                        }
                        break;
                    case ROTATE_L:
                        tetromino.rotation = (--tetromino.rotation % 4 + 4) % 4;
                        for (auto &piece : tetromino.blocks) {
                            piece = Point(+piece.y, -piece.x);
                        }
                        break;
                    case ROTATE_2:
                        tetromino.rotation =
                            ((tetromino.rotation += 2) % 4 + 4) % 4;
                        for (auto &piece : tetromino.blocks) {
                            piece = Point(-piece.x, -piece.y);
                        }
                        break;
                    default:
                        break;
                }
                auto &offsetArray =
                    tetromino.type == I ? OFFSETS_I : OFFSETS_JLSTZ;
                for (int i = 0; i < 5; i++) {
                    auto offset = offsetArray.at(original.rotation).at(i) -
                                  offsetArray.at(tetromino.rotation).at(i);
                    tetromino.pos = original.pos + offset;
                    //	Check for collision with each offset.
                    //	Return with the first offset that didn't collied
                    auto collision = hasCollied(tetromino);
                    if (!collision) {
                        return true;
                    }
                }
            }
    }

    auto collision = hasCollied(tetromino);
    if (collision) {
        tetromino = original;
    }

    return !collision;
}

void Logic::swapTetromino() {
    if (canSwap_) {
        if (firstSwap_) {
            heldTetrominoType_ = activeTetromino_.type;
            activeTetromino_ = nextQueue_.at(0);
            for (auto i = 0; i < 4; i++) {
                nextQueue_.at(i) = nextQueue_.at(i + 1);
            }
            nextQueue_.at(4) = generateTetromino();

            firstSwap_ = false;
        } else {
            auto original = activeTetromino_.type;
            activeTetromino_ = TETROMINOES.at(heldTetrominoType_);
            heldTetrominoType_ = original;
            canSwap_ = false;
        }
    }
}

Logic::Status Logic::getStatus() const {
    return status_;
}

Logic::GameMode Logic::getGameMode() const {
    return gameMode_;
}

const Logic::ColorMap &Logic::getMap() const {
    return map_;
}

const Tetromino &Logic::getActiveTetromino() const {
    return activeTetromino_;
}

Tetromino Logic::getGhost() const {
    auto ghost = activeTetromino_;
    while (moveTetromino(ghost, Movement::DOWN))
        ;
    return ghost;
}

const std::array<Tetromino, Logic::N_NEXT_TETROMINOES> &Logic::getNextQueue()
    const {
    return nextQueue_;
}

std::optional<Tetromino> Logic::getHeldTetromino() const {
    if (firstSwap_) {
        return std::nullopt;
    }
    return TETROMINOES.at(heldTetrominoType_);
}

double Logic::getElapsedTime() const {
    return elapsedTime_;
}

uint32_t Logic::getScore() const {
    return score_;
}

uint32_t Logic::getLevel() const {
    return level_;
}

uint32_t Logic::getTotalLinesCleared() const {
    return totalLinesCleared_;
}

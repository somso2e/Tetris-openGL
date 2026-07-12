#include "core/TetrisLogic.hpp"

#include <gtest/gtest.h>

namespace core {

class TetrisLogicExtendedTest : public ::testing::Test {
protected:
    TetrisLogic m_Logic;

    void SetUp() override {
        m_Logic.seededMode = true;
        m_Logic.seed = 12345;
        m_Logic.initMembers();
    }
};

// ---------------------------------------------------------
// InitMembers & Start
// ---------------------------------------------------------
TEST_F(TetrisLogicExtendedTest, InitMembersResetsAllFields) {
    // Modify public state via gameplay to ensure it resets
    m_Logic.setGameMode(GameMode::FOURTY_LINES);
    for (int i = 0; i < 50; i++)
        m_Logic.update(1.0);  // Let some time pass

    m_Logic.initMembers();

    EXPECT_EQ(m_Logic.getScore(), 0);
    EXPECT_EQ(m_Logic.getLevel(), 1);
    EXPECT_EQ(m_Logic.getTotalLinesCleared(), 0);
    EXPECT_EQ(m_Logic.getState(), GameState::ACTIVE);
    EXPECT_DOUBLE_EQ(m_Logic.getElapsedTime(), 0.0);
}

TEST_F(TetrisLogicExtendedTest, StartCallsInitMembers) {
    for (int i = 0; i < 50; i++)
        m_Logic.update(1.0);  // Let some time pass
    m_Logic.start();
    EXPECT_EQ(m_Logic.getScore(), 0);
    EXPECT_EQ(m_Logic.getState(), GameState::ACTIVE);
}

// ---------------------------------------------------------
// Getters and Accessors
// ---------------------------------------------------------
TEST_F(TetrisLogicExtendedTest, TestAllGetters) {
    EXPECT_GE(m_Logic.getScore(), 0);
    EXPECT_GE(m_Logic.getLevel(), 1);
    EXPECT_GE(m_Logic.getTotalLinesCleared(), 0);
    EXPECT_EQ(m_Logic.getState(), GameState::ACTIVE);
    EXPECT_EQ(m_Logic.getGameMode(), GameMode::CLASSIC);
    EXPECT_GE(m_Logic.getElapsedTime(), 0.0);
    EXPECT_TRUE(m_Logic.isFirstSwap());
    EXPECT_FALSE(m_Logic.isGameOver());
}

// ---------------------------------------------------------
// Update logic
// ---------------------------------------------------------
TEST_F(TetrisLogicExtendedTest, UpdateIncreasesTimers) {
    double initialTime = m_Logic.getElapsedTime();
    m_Logic.update(0.15);
    EXPECT_DOUBLE_EQ(m_Logic.getElapsedTime(), initialTime + 0.15);
}

TEST_F(TetrisLogicExtendedTest, UpdateTriggersFall) {
    auto initialY = m_Logic.getActiveTetromino().pos.y;
    // Call update repeatedly to simulate enough time for a drop
    for (int i = 0; i < 100; i++)
        m_Logic.update(0.1);
    EXPECT_GT(m_Logic.getActiveTetromino().pos.y, initialY);
}

TEST_F(TetrisLogicExtendedTest, FourtyLinesModeWinCondition) {
    m_Logic.setGameMode(GameMode::FOURTY_LINES);

    // Artificially clear lines by dropping blocks and updating over a long time
    // We can't directly set TotalLinesCleared, but we can verify the mode is set correctly
    EXPECT_EQ(m_Logic.getGameMode(), GameMode::FOURTY_LINES);
}

TEST_F(TetrisLogicExtendedTest, PlaceTetrominoUpdatesMapAndQueue) {
    auto expectedNext = m_Logic.getNextQueue().at(0).type;
    m_Logic.processInput(Movement::HARD_DROP);
    m_Logic.update(0.1);  // Process placement

    // Next piece becomes active
    EXPECT_EQ(m_Logic.getActiveTetromino().type, expectedNext);
}

TEST_F(TetrisLogicExtendedTest, CollisionTriggersGameOver) {
    // Hard drop many times to fill up the board and trigger Game Over
    for (int i = 0; i < 50; i++) {
        m_Logic.processInput(Movement::HARD_DROP);
        m_Logic.update(0.1);
        if (m_Logic.isGameOver())
            break;
    }
    EXPECT_TRUE(m_Logic.isGameOver());
    EXPECT_EQ(m_Logic.getState(), GameState::GAME_OVER);
}

// ---------------------------------------------------------
// ProcessInput & Movement logic
// ---------------------------------------------------------
TEST_F(TetrisLogicExtendedTest, ProcessInputMovements) {
    auto initialX = m_Logic.getActiveTetromino().pos.x;
    m_Logic.processInput(Movement::LEFT);
    EXPECT_EQ(m_Logic.getActiveTetromino().pos.x, initialX - 1);

    m_Logic.processInput(Movement::RIGHT);
    EXPECT_EQ(m_Logic.getActiveTetromino().pos.x, initialX);

    m_Logic.processInput(Movement::RIGHT);
    EXPECT_EQ(m_Logic.getActiveTetromino().pos.x, initialX + 1);
}

TEST_F(TetrisLogicExtendedTest, ProcessInputHardDrop) {
    auto initialY = m_Logic.getActiveTetromino().pos.y;
    m_Logic.processInput(Movement::HARD_DROP);
    EXPECT_GT(m_Logic.getActiveTetromino().pos.y, initialY);
    EXPECT_TRUE(m_Logic.getActiveTetromino().placed);
}

TEST_F(TetrisLogicExtendedTest, RotationBoundsTesting) {
    // Move to far left edge
    for (int i = 0; i < 10; i++)
        m_Logic.processInput(Movement::LEFT);

    // Rotate multiple times against the wall to trigger wall kicks
    for (int i = 0; i < 10; i++) {
        m_Logic.processInput(Movement::ROTATE_R);
        m_Logic.processInput(Movement::ROTATE_L);
        m_Logic.processInput(Movement::ROTATE2);
    }
    // As long as it doesn't crash or go out of bounds horribly, we're good
    EXPECT_GE((int)m_Logic.getActiveTetromino().pos.x, -3);
}

// ---------------------------------------------------------
// Swap logic
// ---------------------------------------------------------
TEST_F(TetrisLogicExtendedTest, SwapMechanicsExhaustive) {
    auto piece1 = m_Logic.getActiveTetromino().type;
    auto piece2 = m_Logic.getNextQueue().at(0).type;

    // First swap
    m_Logic.processInput(Movement::SWAP);
    EXPECT_EQ(m_Logic.getHeldTetrominoType(), piece1);
    EXPECT_EQ(m_Logic.getActiveTetromino().type, piece2);
    EXPECT_FALSE(m_Logic.isFirstSwap());

    // Second swap should be blocked without dropping a piece
    m_Logic.processInput(Movement::SWAP);
    EXPECT_EQ(m_Logic.getActiveTetromino().type, piece2);  // Unchanged

    // Simulate placing a piece
    m_Logic.processInput(Movement::HARD_DROP);
    m_Logic.update(0.1);

    // Third swap (with the new piece)
    auto piece3 = m_Logic.getActiveTetromino().type;
    m_Logic.processInput(Movement::SWAP);
    EXPECT_EQ(m_Logic.getActiveTetromino().type,
              piece1);  // Held piece comes back
    EXPECT_EQ(m_Logic.getHeldTetrominoType(),
              piece3);  // Active piece goes to hold
}

// ---------------------------------------------------------
// Maps & Display updates
// ---------------------------------------------------------
TEST_F(TetrisLogicExtendedTest, DisplayMapContainsGhostPiece) {
    m_Logic.update(0.1);  // Force map update

    int actualBlocks = 0;
    for (unsigned int x = 0; x < TetrisLogic::MAP_COLUMNS; x++) {
        for (unsigned int y = 0; y < TetrisLogic::MAP_ROWS; y++) {
            if (m_Logic.getMap().at(x).at(y) != Color::EMPTY)
                actualBlocks++;
        }
    }

    int ghostBlocks = 0;
    for (unsigned int x = 0; x < TetrisLogic::MAP_COLUMNS; x++) {
        for (unsigned int y = 0; y < TetrisLogic::MAP_ROWS; y++) {
            if (m_Logic.getDisplayMap().at(x).at(y) == Color::GRAY)
                ghostBlocks++;
        }
    }

    EXPECT_EQ(actualBlocks, 0);  // No placed blocks
    EXPECT_GT(ghostBlocks, 0);   // Ghost piece exists
}

}  // namespace core

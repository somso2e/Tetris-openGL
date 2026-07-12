#include "core/Tetromino.hpp"

#include <gtest/gtest.h>

#include <vector>

using namespace core;

TEST(ColorTest, Enums) {
    EXPECT_NE(Color::EMPTY, Color::CYAN);
    EXPECT_NE(Color::CYAN, Color::YELLOW);
    EXPECT_NE(Color::YELLOW, Color::BLUE);
    EXPECT_NE(Color::BLUE, Color::ORANGE);
    EXPECT_NE(Color::ORANGE, Color::MAGENTA);
    EXPECT_NE(Color::MAGENTA, Color::GREEN);
    EXPECT_NE(Color::GREEN, Color::RED);
    EXPECT_NE(Color::RED, Color::GRAY);
}

TEST(TetrominoTypeTest, Enums) {
    EXPECT_NE(TetrominoType::I, TetrominoType::O);
    EXPECT_NE(TetrominoType::J, TetrominoType::L);
    EXPECT_NE(TetrominoType::Z, TetrominoType::I);
}

TEST(TetrominoTest, DefaultInitialization) {
    Tetromino t{};
    EXPECT_EQ(t.color, Color::EMPTY);
    // Uninitialized enum might be anything, so we don't assert it strictly
    // Or we assert it to 0 (which is I)
    EXPECT_EQ(t.type, TetrominoType::I);
    EXPECT_EQ(t.pos.x, 0);
    EXPECT_EQ(t.pos.y, 0);
    EXPECT_EQ(t.rotation, 0);
    EXPECT_FALSE(t.placed);

    // Default blocks should be 0,0
    for (const auto &block : t.blocks) {
        EXPECT_EQ(block.x, 0);
        EXPECT_EQ(block.y, 0);
    }
}

TEST(TetrominoTest, ParameterizedInitialization) {
    std::array<Point, 4> blocks = {Point(0, 0), Point(1, 0), Point(0, 1),
                                   Point(1, 1)};
    Point pos(5, 5);
    Tetromino t(blocks, Color::BLUE, TetrominoType::O, pos);

    EXPECT_EQ(t.color, Color::BLUE);
    EXPECT_EQ(t.type, TetrominoType::O);
    EXPECT_EQ(t.pos.x, 5);
    EXPECT_EQ(t.pos.y, 5);

    EXPECT_EQ(t.blocks[0].x, 0);
    EXPECT_EQ(t.blocks[3].y, 1);
}

TEST(TetrominoTest, CopyConstructorAndAssignment) {
    std::array<Point, 4> blocks = {Point(0, 0), Point(1, 0), Point(0, 1),
                                   Point(1, 1)};
    Tetromino t1(blocks, Color::BLUE, TetrominoType::O, Point(5, 5));
    t1.rotation = 2;
    t1.placed = true;

    Tetromino t2(t1);
    EXPECT_EQ(t2.color, Color::BLUE);
    EXPECT_EQ(t2.rotation, 2);
    EXPECT_TRUE(t2.placed);

    Tetromino t3;
    t3 = t1;
    EXPECT_EQ(t3.color, Color::BLUE);
    EXPECT_EQ(t3.rotation, 2);
    EXPECT_TRUE(t3.placed);
}

TEST(TetrominoTest, BlockManipulation) {
    Tetromino t;
    t.blocks[0] = Point(10, 10);
    t.blocks[1] = Point(-5, -5);

    EXPECT_EQ(t.blocks[0].x, 10);
    EXPECT_EQ(t.blocks[1].y, -5);
}

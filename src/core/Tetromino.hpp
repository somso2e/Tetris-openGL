#pragma once
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include <array>
#include <vector>

namespace core {

typedef glm::vec<2, unsigned int> Point;

typedef glm::vec4 Color_t;
namespace Color {
    // Constants used directly as glm::vec4
    constexpr Color_t EMPTY = glm::vec4(0.0f);
    constexpr Color_t WHITE = glm::vec4(1.0f);
    constexpr Color_t GRAY = glm::vec4(0.65f, 0.65f, 0.65f, 1.0f);
    constexpr Color_t YELLOW = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f);
    constexpr Color_t GREEN = glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
    constexpr Color_t ORANGE = glm::vec4(1.0f, 0.6f, 0.0f, 1.0f);
    constexpr Color_t CYAN = glm::vec4(0.4f, 1.0f, 0.8f, 1.0f);
    constexpr Color_t MAGENTA = glm::vec4(1.0f, 0.0f, 1.0f, 1.0f);
    constexpr Color_t PINK = glm::vec4(1.0f, 0.4f, 0.7f, 1.0f);
    constexpr Color_t RED = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
    constexpr Color_t BLUE = glm::vec4(0.0f, 0.3f, 1.0f, 1.0f);
    constexpr Color_t GRAY1 = glm::vec4(0.129f, 0.129f, 0.129f, 1.0f);
    constexpr Color_t GRAY2 = glm::vec4(0.16f, 0.16f, 0.16f, 1.0f);
    constexpr Color_t GRAY3 = glm::vec4(0.3f, 0.35f, 0.35f, 1.0f);
}  // namespace Color
enum TetrominoType { I, O, J, L, T, S, Z };

struct Tetromino {
    std::array<Point, 4> blocks;
    Color_t color;
    TetrominoType type;
    Point pos;
    int rotation = 0;
    bool placed = false;
};

template <std::size_t size_x, std::size_t size_y, typename type>
using Grid = std::array<std::array<type, size_y>, size_x>;

template <std::size_t size_x, std::size_t size_y>
using ColorGrid = Grid<size_x, size_y, core::Color_t>;

extern const std::vector<Tetromino> TETROMINOES;

}  // namespace core

#pragma once
#include "engine/graphics/Renderer.hpp"
#include "engine/utils/utils.hpp"

#include <glm/glm.hpp>

namespace layout {

inline constexpr glm::vec2 CENTER = engine::relative(0.5f, 0.5f);

inline constexpr float FONT_SIZE = engine::Renderer::WINDOW_HEIGHT / 20.0f;
inline constexpr float TITLE_SIZE = engine::Renderer::WINDOW_HEIGHT / 4.0f;

inline constexpr glm::vec2 BUTTON_SIZE = engine::relative(1.0f / 3, 1.0f / 9);

inline constexpr float OVERLAY_SIZE = engine::Renderer::WINDOW_HEIGHT / 8.0f;

// Hotkeys and high scores tables
inline constexpr int TABLE_ROWS = 12;
inline constexpr glm::vec2 TABLE_CELL_SIZE =
    engine::relative(0.0f, 1.0f / TABLE_ROWS).y * glm::vec2(7.0f, 1.0f);
inline constexpr glm::vec2 TABLE_POS =
    engine::relative(0.5f, 0.0f) - glm::vec2(TABLE_CELL_SIZE.x, 0.0f);

}  // namespace layout

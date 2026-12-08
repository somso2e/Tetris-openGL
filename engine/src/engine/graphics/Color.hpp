#pragma once
#include <glm/vec4.hpp>

namespace engine::color {

inline constexpr glm::vec4 BLACK{0.0f, 0.0f, 0.0f, 1.0f};
inline constexpr glm::vec4 WHITE{1.0f, 1.0f, 1.0f, 1.0f};
inline constexpr glm::vec4 GRAY{0.5f, 0.5f, 0.5f, 1.0f};
inline constexpr glm::vec4 RED{1.0f, 0.0f, 0.0f, 1.0f};
inline constexpr glm::vec4 GREEN{0.0f, 1.0f, 0.0f, 1.0f};
inline constexpr glm::vec4 BLUE{0.0f, 0.0f, 1.0f, 1.0f};
inline constexpr glm::vec4 YELLOW{1.0f, 1.0f, 0.0f, 1.0f};
inline constexpr glm::vec4 CYAN{0.0f, 1.0f, 1.0f, 1.0f};
inline constexpr glm::vec4 MAGENTA{1.0f, 0.0f, 1.0f, 1.0f};

}  // namespace engine::color

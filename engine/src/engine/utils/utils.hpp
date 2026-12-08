#pragma once
#include "engine/graphics/Renderer.hpp"

#include <glm/glm.hpp>

#include <string>

namespace engine {

std::string time2str(double elapsedTime);

static constexpr glm::vec2 relative(float x, float y) {
    return engine::Renderer::WINDOW_SIZE * glm::vec2(x, y);
}

}  // namespace engine

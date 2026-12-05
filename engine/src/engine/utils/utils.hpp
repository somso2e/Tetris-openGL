#pragma once
#include <glm/glm.hpp>

#include <string>

namespace engine {

// Formats a duration in seconds as "MM:SS:mmm"
std::string time2str(double elapsedTime);

// Position or size as a fraction of the window, (0.5, 0.5) is the center
glm::vec2 relative(float x, float y);

}  // namespace engine

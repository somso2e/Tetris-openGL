#include "utils.hpp"

#include "engine/graphics/Renderer.hpp"

#include <cstdio>

namespace engine {

std::string time2str(double elapsedTime) {
    auto t = elapsedTime;
    int min = (int)t / 60;
    t -= 60 * min;
    int sec = (int)t;
    t -= sec;
    int millis = t * 1000;
    char str[10]{};
    std::snprintf(str, 10, "%02d:%02d:%03d", min, sec, millis);
    // sprintf_s(str, "%02d:%02d:%03d", min, sec, millis);
    return std::string(str);
}

glm::vec2 relative(float x, float y) {
    return engine::Renderer::WINDOW_SIZE * glm::vec2(x, y);
}

}  // namespace engine

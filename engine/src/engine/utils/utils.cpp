#include "utils.hpp"

#include <format>

namespace engine {

std::string time2str(double elapsedTime) {
    const auto totalMillis = static_cast<long long>(elapsedTime * 1000);
    return std::format("{:02}:{:02}:{:03}", totalMillis / 60000,
                       totalMillis / 1000 % 60, totalMillis % 1000);
}

}  // namespace engine

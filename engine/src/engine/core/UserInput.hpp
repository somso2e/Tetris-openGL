#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <array>
#include <cstdint>
#include <string>

namespace engine {

class UserInput final {
public:
    bool isKeyPressed(int key);
    bool isKeyHeld(int key, double repeatInterval = 0.033,
                   double repeatDelay = 0.150);

    void onKey(int key, int action);

    // Returns the last pressed key that hasn't been processed yet, and marks it
    // as processed. Returns GLFW_KEY_UNKNOWN if there is none.
    int getLastPressedKey();
    bool isKeyReleased(int key) const;

    static std::string getKeyName(int key);

private:
    static constexpr int N_KEYS = 350;
    uint8_t keys_[N_KEYS]{GLFW_RELEASE};
    bool keysProcessed_[N_KEYS]{false};
    std::array<double, N_KEYS> keysRepeatTimer_{0.0};
    int lastPressedKey_ = GLFW_KEY_UNKNOWN;
};

}  // namespace engine

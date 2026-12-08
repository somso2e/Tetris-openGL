#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace engine {

class UserInput final {
private:
    UserInput() = default;

public:
    static UserInput &instance();

    UserInput(const UserInput &) = delete;
    UserInput &operator=(const UserInput &) = delete;

    bool isKeyPressed(int key);
    bool isKeyHeld(int key, double repeatInterval = 0.033,
                   double repeatDelay = 0.150);
    bool isKeyReleased(int key) const;

    void bind(int id, int key);

    bool isHotkeyPressed(int id);
    bool isHotkeyHeld(int id, double repeatInterval = 0.033,
                      double repeatDelay = 0.150);
    bool isHotkeyReleased(int id) const;

    bool isRightMousePressed();

    bool isLeftMousePressed();
    const glm::vec2 &mousePos() const;

    // Returns the last pressed key that hasn't been processed yet, and marks it
    // as processed. Returns GLFW_KEY_UNKNOWN if there is none.
    int getLastPressedKey();

    void onKey(int key, int action);
    void onMouseMove(double x, double y);
    void onMouseButton(int button, int action);

    static std::string getKeyName(int key);
    std::string getHotkeyName(int id) const;

    static constexpr int N_KEYS = 350;

private:
    int boundKey(int id) const;

    uint8_t keys_[N_KEYS]{GLFW_RELEASE};
    bool keysProcessed_[N_KEYS]{false};
    std::array<double, N_KEYS> keysRepeatTimer_{0.0};
    int lastPressedKey_ = GLFW_KEY_UNKNOWN;

    glm::vec2 mousePos_{0.0f};

    bool rightMouse_ = false;
    bool leftMouse_ = false;

    std::unordered_map<int, int> bindings_;
};
UserInput &userInput();

}  // namespace engine

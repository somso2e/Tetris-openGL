#include "UserInput.hpp"

namespace engine {

UserInput &UserInput::instance() {
    static UserInput instance;
    return instance;
}

UserInput &userInput() {
    return UserInput::instance();
}

bool UserInput::isKeyPressed(int key) {
    if (key <= 0 || key >= N_KEYS) {
        return false;
    }

    if (keys_[key] == GLFW_PRESS && !keysProcessed_[key]) {
        keysProcessed_[key] = true;
        return true;
    }
    return false;
}

bool UserInput::isKeyHeld(int key, double repeatInterval, double repeatDelay) {
    if (key <= 0 || key >= N_KEYS) {
        return false;
    }
    const auto timeNow = glfwGetTime();
    if (keys_[key] == GLFW_PRESS && !keysProcessed_[key]) {
        keysProcessed_[key] = true;
        keysRepeatTimer_[key] = timeNow + repeatDelay;
        return true;
    } else if (keys_[key] != GLFW_RELEASE) {
        if (keysProcessed_[key] &&
            timeNow >= keysRepeatTimer_[key] + repeatInterval) {
            keysRepeatTimer_[key] = timeNow;
            return true;
        }
    }
    return false;
}

bool UserInput::isKeyReleased(int key) const {
    if (key <= 0 || key >= N_KEYS) {
        return true;
    }
    return keys_[key] == GLFW_RELEASE;
}

void UserInput::bind(int id, int key) {
    bindings_[id] = key;
}

int UserInput::boundKey(int id) const {
    const auto it = bindings_.find(id);
    return it != bindings_.end() ? it->second : GLFW_KEY_UNKNOWN;
}

bool UserInput::isHotkeyPressed(int id) {
    return isKeyPressed(boundKey(id));
}

bool UserInput::isHotkeyHeld(int id, double repeatInterval,
                             double repeatDelay) {
    return isKeyHeld(boundKey(id), repeatInterval, repeatDelay);
}

bool UserInput::isHotkeyReleased(int id) const {
    return isKeyReleased(boundKey(id));
}

int UserInput::getLastPressedKey() {
    const int key = lastPressedKey_;
    if (key == GLFW_KEY_UNKNOWN || keys_[key] != GLFW_PRESS ||
        keysProcessed_[key]) {
        return GLFW_KEY_UNKNOWN;
    }
    keysProcessed_[key] = true;
    lastPressedKey_ = GLFW_KEY_UNKNOWN;
    return key;
}

void UserInput::onKey(int key, int action) {
    if (0 < key && key < N_KEYS) {
        keys_[key] = action;
        if (action == GLFW_PRESS) {
            lastPressedKey_ = key;
        }
        if (action == GLFW_RELEASE) {
            keysProcessed_[key] = false;
        }
    }
};

bool UserInput::isRightMousePressed() {
    const bool pressed = rightMouse_;
    rightMouse_ = false;
    return pressed;
}

bool UserInput::isLeftMousePressed() {
    const bool pressed = leftMouse_;
    leftMouse_ = false;
    return pressed;
}

const glm::vec2 &UserInput::mousePos() const {
    return mousePos_;
}

void UserInput::onMouseMove(double x, double y) {
    mousePos_ = glm::vec2(x, y);
}

void UserInput::onMouseButton(int button, int action) {
    const bool pressed = action == GLFW_PRESS;
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        leftMouse_ = pressed;
    } else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        rightMouse_ = pressed;
    }
}

std::string UserInput::getHotkeyName(int id) const {
    return getKeyName(boundKey(id));
}
std::string UserInput::getKeyName(int key) {
    static constexpr auto names = []() {
        std::array<const char *, N_KEYS> a;
        a.fill("UNKNOWN");

        a[GLFW_KEY_SPACE] = "SPACE";
        a[GLFW_KEY_APOSTROPHE] = "'";
        a[GLFW_KEY_COMMA] = ",";
        a[GLFW_KEY_MINUS] = "-";
        a[GLFW_KEY_PERIOD] = ".";
        a[GLFW_KEY_SLASH] = "/";
        a[GLFW_KEY_0] = "0";
        a[GLFW_KEY_1] = "1";
        a[GLFW_KEY_2] = "2";
        a[GLFW_KEY_3] = "3";
        a[GLFW_KEY_4] = "4";
        a[GLFW_KEY_5] = "5";
        a[GLFW_KEY_6] = "6";
        a[GLFW_KEY_7] = "7";
        a[GLFW_KEY_8] = "8";
        a[GLFW_KEY_9] = "9";
        a[GLFW_KEY_SEMICOLON] = ";";
        a[GLFW_KEY_EQUAL] = "=";
        a[GLFW_KEY_A] = "A";
        a[GLFW_KEY_B] = "B";
        a[GLFW_KEY_C] = "C";
        a[GLFW_KEY_D] = "D";
        a[GLFW_KEY_E] = "E";
        a[GLFW_KEY_F] = "F";
        a[GLFW_KEY_G] = "G";
        a[GLFW_KEY_H] = "H";
        a[GLFW_KEY_I] = "I";
        a[GLFW_KEY_J] = "J";
        a[GLFW_KEY_K] = "K";
        a[GLFW_KEY_L] = "L";
        a[GLFW_KEY_M] = "M";
        a[GLFW_KEY_N] = "N";
        a[GLFW_KEY_O] = "O";
        a[GLFW_KEY_P] = "P";
        a[GLFW_KEY_Q] = "Q";
        a[GLFW_KEY_R] = "R";
        a[GLFW_KEY_S] = "S";
        a[GLFW_KEY_T] = "T";
        a[GLFW_KEY_U] = "U";
        a[GLFW_KEY_V] = "V";
        a[GLFW_KEY_W] = "W";
        a[GLFW_KEY_X] = "X";
        a[GLFW_KEY_Y] = "Y";
        a[GLFW_KEY_Z] = "Z";
        a[GLFW_KEY_LEFT_BRACKET] = "[";
        a[GLFW_KEY_BACKSLASH] = "\\";
        a[GLFW_KEY_RIGHT_BRACKET] = "]";
        a[GLFW_KEY_GRAVE_ACCENT] = "`";
        a[GLFW_KEY_WORLD_1] = "NON-US #1";
        a[GLFW_KEY_WORLD_2] = "NON-US #2";
        a[GLFW_KEY_ESCAPE] = "ESC";
        a[GLFW_KEY_ENTER] = "ENTER";
        a[GLFW_KEY_TAB] = "TAB";
        a[GLFW_KEY_BACKSPACE] = "BACKSPACE";
        a[GLFW_KEY_INSERT] = "INSERT";
        a[GLFW_KEY_DELETE] = "DELETE";
        a[GLFW_KEY_RIGHT] = "RIGHT ARROW";
        a[GLFW_KEY_LEFT] = "LEFT ARROW";
        a[GLFW_KEY_DOWN] = "DOWN ARROW";
        a[GLFW_KEY_UP] = "UP ARROW";
        a[GLFW_KEY_PAGE_UP] = "PAGE UP";
        a[GLFW_KEY_PAGE_DOWN] = "PAGE DOWN";
        a[GLFW_KEY_HOME] = "HOME";
        a[GLFW_KEY_END] = "END";
        a[GLFW_KEY_CAPS_LOCK] = "CAPS LOCK";
        a[GLFW_KEY_SCROLL_LOCK] = "SCROLL LOCK";
        a[GLFW_KEY_NUM_LOCK] = "NUM LUCK";
        a[GLFW_KEY_PRINT_SCREEN] = "PRINT SCREEN";
        a[GLFW_KEY_PAUSE] = "PAUSE";
        a[GLFW_KEY_F1] = "F1";
        a[GLFW_KEY_F2] = "F2";
        a[GLFW_KEY_F3] = "F3";
        a[GLFW_KEY_F4] = "F4";
        a[GLFW_KEY_F5] = "F5";
        a[GLFW_KEY_F6] = "F6";
        a[GLFW_KEY_F7] = "F7";
        a[GLFW_KEY_F8] = "F8";
        a[GLFW_KEY_F9] = "F9";
        a[GLFW_KEY_F10] = "F10";
        a[GLFW_KEY_F11] = "F11";
        a[GLFW_KEY_F12] = "F12";
        a[GLFW_KEY_F13] = "F13";
        a[GLFW_KEY_F14] = "F14";
        a[GLFW_KEY_F15] = "F15";
        a[GLFW_KEY_F16] = "F16";
        a[GLFW_KEY_F17] = "F17";
        a[GLFW_KEY_F18] = "F18";
        a[GLFW_KEY_F19] = "F19";
        a[GLFW_KEY_F20] = "F20";
        a[GLFW_KEY_F21] = "F21";
        a[GLFW_KEY_F22] = "F22";
        a[GLFW_KEY_F23] = "F23";
        a[GLFW_KEY_F24] = "F24";
        a[GLFW_KEY_F25] = "F25";
        a[GLFW_KEY_KP_0] = "KEYPAD 0";
        a[GLFW_KEY_KP_1] = "KEYPAD 1";
        a[GLFW_KEY_KP_2] = "KEYPAD 2";
        a[GLFW_KEY_KP_3] = "KEYPAD 3";
        a[GLFW_KEY_KP_4] = "KEYPAD 4";
        a[GLFW_KEY_KP_5] = "KEYPAD 5";
        a[GLFW_KEY_KP_6] = "KEYPAD 6";
        a[GLFW_KEY_KP_7] = "KEYPAD 7";
        a[GLFW_KEY_KP_8] = "KEYPAD 8";
        a[GLFW_KEY_KP_9] = "KEYPAD 9";
        a[GLFW_KEY_KP_DECIMAL] = "KEYPAD DECIMAL";
        a[GLFW_KEY_KP_DIVIDE] = "KEYPAD /";
        a[GLFW_KEY_KP_MULTIPLY] = "KEYPAD *";
        a[GLFW_KEY_KP_SUBTRACT] = "KEYPAD -";
        a[GLFW_KEY_KP_ADD] = "KEYPAD +";
        a[GLFW_KEY_KP_ENTER] = "KEYPAD ENTER";
        a[GLFW_KEY_KP_EQUAL] = "KEYPAD =";
        a[GLFW_KEY_LEFT_SHIFT] = "LEFT SHIFT";
        a[GLFW_KEY_LEFT_CONTROL] = "LEFT CTRL";
        a[GLFW_KEY_LEFT_ALT] = "LEFT ALT";
        a[GLFW_KEY_LEFT_SUPER] = "LEFT SUPER";
        a[GLFW_KEY_RIGHT_SHIFT] = "RIGHT SHIFT";
        a[GLFW_KEY_RIGHT_CONTROL] = "RIGHT CONTROL";
        a[GLFW_KEY_RIGHT_ALT] = "RIGHT ALT";
        a[GLFW_KEY_RIGHT_SUPER] = "RIGHT SUPER";
        a[GLFW_KEY_MENU] = "MENU";
        a[349] = "PRESS NEW KEY";
        return a;
    }();
    if (0 < key && key < N_KEYS) {
        return names[key];
    } else {
        return "UNKOWN";
    }
}

}  // namespace engine

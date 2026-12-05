#include "Screen.hpp"

Screen::Screen(ScreenManager &screenManager)
    : screenManager_(screenManager) {
}

Screen::~Screen() = default;

void Screen::onEnter() {
}

bool Screen::isOverlay() const {
    return false;
}

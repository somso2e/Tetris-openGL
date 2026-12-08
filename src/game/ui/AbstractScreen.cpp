#include "AbstractScreen.hpp"

AbstractScreen::AbstractScreen(ScreenManager &screenManager)
    : screenManager_(screenManager) {
}

AbstractScreen::~AbstractScreen() = default;

void AbstractScreen::onEnter() {
}

bool AbstractScreen::isOverlay() const {
    return false;
}

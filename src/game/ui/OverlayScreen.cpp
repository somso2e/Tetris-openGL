#include "OverlayScreen.hpp"

#include "engine/utils/utils.hpp"
#include "ScreenManager.hpp"

OverlayScreen::OverlayScreen(ScreenManager &screenManager)
    : Screen(screenManager)
    , dimBackground_(engine::Rectangle(&screenManager_.renderer())) {
    dimBackground_.setPosition(glm::vec2(0.0f))
        .setSize(engine::relative(1.0f, 1.0f))
        .setColor(glm::vec4(0.0f, 0.0f, 0.0f, 0.8f));
}

void OverlayScreen::render() {
    dimBackground_.draw();
    renderContent();
}

bool OverlayScreen::isOverlay() const {
    return true;
}

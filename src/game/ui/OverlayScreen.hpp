#pragma once
#include "engine/core/Rectangle.hpp"
#include "engine/graphics/Renderer.hpp"
#include "Screen.hpp"

// A screen drawn over the game screen, behind a dimmed background
class OverlayScreen : public Screen {
public:
    explicit OverlayScreen(ScreenManager &screenManager);

    // Draws the dimmed background, then renderContent()
    void render() final;
    bool isOverlay() const final;

protected:
    virtual void renderContent() = 0;

    // Base size the overlays scale their content by
    static constexpr float PAUSE_BUTTON_SIZE =
        engine::Renderer::WINDOW_HEIGHT / 8.0f;

private:
    engine::Rectangle dimBackground_;
};

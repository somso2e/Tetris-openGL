#pragma once
#include "AbstractScreen.hpp"
#include "engine/core/Rectangle.hpp"

class OverlayScreen : public AbstractScreen {
public:
    explicit OverlayScreen(ScreenManager &screenManager);

    void render() final;
    bool isOverlay() const final;

protected:
    virtual void renderContent() = 0;

private:
    engine::Rectangle dimBackground_;
};

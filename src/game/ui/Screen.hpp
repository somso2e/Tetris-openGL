#pragma once

class ScreenManager;

class Screen {
public:
    explicit Screen(ScreenManager &screenManager);
    virtual ~Screen();

    virtual void update() = 0;
    virtual void render() = 0;
    virtual void processInput() = 0;

    // Called when the manager switches to this screen from another one.
    // Does nothing by default.
    virtual void onEnter();
    // Overlays are drawn on top of the game screen. False by default.
    virtual bool isOverlay() const;

protected:
    ScreenManager &screenManager_;
};

#pragma once

class ScreenManager;

class AbstractScreen {
public:
    explicit AbstractScreen(ScreenManager &screenManager);
    virtual ~AbstractScreen();

    virtual void update() = 0;
    virtual void render() = 0;
    virtual void processInput() = 0;

    virtual void onEnter();

    virtual bool isOverlay() const;

protected:
    ScreenManager &screenManager_;
};

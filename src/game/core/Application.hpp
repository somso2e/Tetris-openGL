#pragma once
#include "engine/core/UserInput.hpp"
#include "engine/core/Window.hpp"
#include "engine/graphics/Font.hpp"
#include "engine/graphics/Renderer.hpp"
#include "game/ui/ScreenManager.hpp"
#include "Logic.hpp"

#include <filesystem>
#include <memory>
#include <string>

class Application final {
public:
    // baseDir is the folder res/ and settings.json are in
    explicit Application(const std::filesystem::path &baseDir);
    ~Application();

    int start();
    void update();
    // One frame. Returns false once the window was asked to close.
    bool step();
    void runForever();

    // Path of a file relative to the base folder, like "res/fonts/x.ttf"
    std::string resourcePath(const std::string &relativePath) const;

    // Seconds since the previous frame
    double deltaTime() const;

    const std::unique_ptr<engine::Font> &smallText() const;
    const std::unique_ptr<engine::Font> &bigText() const;

    Logic &logic();
    engine::Renderer &renderer();
    engine::UserInput &userInput();

private:
    void keyCallback(GLFWwindow *window, int key, int scancode, int action,
                     int mods);

    // Members are destroyed in reverse order. The window goes first so the
    // OpenGL context outlives everything that holds GPU resources, and the
    // renderer and fonts come before the screen manager, whose objects keep
    // pointers to them.
    engine::Window window_;
    engine::Renderer renderer_;
    std::unique_ptr<engine::Font> smallText_;
    std::unique_ptr<engine::Font> bigText_;
    engine::UserInput userInput_;
    Logic logic_;
    ScreenManager screenManager_;

    std::filesystem::path baseDir_;

    double lastFrameTime_;
    double deltaTime_;
};

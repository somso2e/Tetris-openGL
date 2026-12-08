#include "Application.hpp"

#include "Settings.hpp"

#include <string>

Application::Application(const std::filesystem::path &baseDir)
    : engine::Application(baseDir, "Tetris")
    , screenManager_(*this) {
}

int Application::onStart() {
    window().setIcon(resourcePath("res/textures/icon2.png").c_str());

    settings().setDirectory(baseDir()).init();

    const std::string fontPath =
        resourcePath("res/fonts/SourceCodePro-Regular.ttf");
    smallFont_.init(fontPath, 128);
    bigFont_.init(fontPath, 400);

    // Needs the renderer and fonts to be ready
    screenManager_.init();
    return 0;
}

void Application::onUpdate(double) {
    screenManager_.update();
}

void Application::onRender() {
    screenManager_.render();
}

engine::Font &Application::smallFont() {
    return smallFont_;
}

engine::Font &Application::bigFont() {
    return bigFont_;
}

Logic &Application::logic() {
    return logic_;
}

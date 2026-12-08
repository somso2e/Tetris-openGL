#include "Application.hpp"

#include <GLFW/glfw3.h>

namespace engine {

Application::Application(const std::filesystem::path &baseDir,
                         const std::string &title)
    : baseDir_(baseDir)
    , title_(title) {
}

Application::~Application() {
    setCurrentRenderer(nullptr);
}

int Application::start() {
    if (window_.init(Renderer::WINDOW_WIDTH, Renderer::WINDOW_HEIGHT,
                     title_.c_str())) {
        return -1;
    }
    window_.attachInput();

    renderer_.init();
    setCurrentRenderer(&renderer_);

    if (onStart()) {
        return -1;
    }
    lastFrameTime_ = glfwGetTime();
    return 0;
}

bool Application::step() {
    if (window_.shouldClose()) {
        return false;
    }
    const double timeNow = glfwGetTime();
    deltaTime_ = timeNow - lastFrameTime_;
    lastFrameTime_ = timeNow;

    onUpdate(deltaTime_);

    renderer_.beginBatch();
    onRender();
    renderer_.endBatch();
    renderer_.flush();

    window_.swapBuffers();
    window_.pollEvents();
    return true;
}

void Application::runForever() {
    while (step()) {
    }
}

const std::filesystem::path &Application::baseDir() const {
    return baseDir_;
}

std::string Application::resourcePath(const std::string &relativePath) const {
    return (baseDir_ / relativePath).string();
}

double Application::deltaTime() const {
    return deltaTime_;
}

Window &Application::window() {
    return window_;
}

}  // namespace engine

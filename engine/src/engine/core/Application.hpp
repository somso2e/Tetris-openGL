#pragma once
#include "engine/graphics/Renderer.hpp"
#include "Window.hpp"

#include <filesystem>
#include <string>

namespace engine {

class Application {
public:
    virtual ~Application();

    Application(const Application &) = delete;
    Application &operator=(const Application &) = delete;

    int start();
    bool step();
    void runForever();

    const std::filesystem::path &baseDir() const;
    std::string resourcePath(const std::string &relativePath) const;
    double deltaTime() const;

protected:
    Application(const std::filesystem::path &baseDir, const std::string &title);

    virtual int onStart() = 0;
    virtual void onUpdate(double deltaTime) = 0;
    virtual void onRender() = 0;

    Window &window();

private:
    // Destroyed after everything a derived class owns, and the window last,
    // so the OpenGL context outlives every GPU resource.
    Window window_;
    Renderer renderer_;

    std::filesystem::path baseDir_;
    std::string title_;
    double lastFrameTime_ = 0.0;
    double deltaTime_ = 0.0;
};

}  // namespace engine

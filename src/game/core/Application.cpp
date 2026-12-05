#include "Application.hpp"

#include "Settings.hpp"

Application::Application(const std::filesystem::path &baseDir)
    : smallText_(std::make_unique<engine::Font>(&renderer_))
    , bigText_(std::make_unique<engine::Font>(&renderer_))
    , screenManager_(*this)
    , baseDir_(baseDir)
    , lastFrameTime_(0.0)
    , deltaTime_(0.0) {
}

Application::~Application() {
}

int Application::start() {
    if (window_.init(engine::Renderer::WINDOW_WIDTH,
                     engine::Renderer::WINDOW_HEIGHT, "Tetris")) {
        return -1;
    }
    window_.setIcon(resourcePath("res/textures/icon2.png").c_str());

    glfwSetWindowUserPointer(window_.getHandle(), this);
    glfwSetKeyCallback(
        window_.getHandle(), [](GLFWwindow *window, auto... args) {
            static_cast<Application *>(glfwGetWindowUserPointer(window))
                ->keyCallback(window, args...);
        });

    settings().setDirectory(baseDir_).init();

    renderer_.init();
    const std::string fontPath =
        resourcePath("res/fonts/SourceCodePro-Regular.ttf");
    smallText_->init(fontPath, 128);
    bigText_->init(fontPath, 400);

    // Needs the renderer and fonts to be ready
    screenManager_.init();

    lastFrameTime_ = glfwGetTime();
    return 0;
}

void Application::update() {
    const double timeNow = glfwGetTime();
    deltaTime_ = timeNow - lastFrameTime_;
    lastFrameTime_ = timeNow;
}

bool Application::step() {
    if (window_.shouldClose()) {
        return false;
    }
    update();
    screenManager_.update();

    renderer_.beginBatch();
    screenManager_.render();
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

std::string Application::resourcePath(const std::string &relativePath) const {
    return (baseDir_ / relativePath).string();
}

double Application::deltaTime() const {
    return deltaTime_;
}

const std::unique_ptr<engine::Font> &Application::smallText() const {
    return smallText_;
}

const std::unique_ptr<engine::Font> &Application::bigText() const {
    return bigText_;
}

Logic &Application::logic() {
    return logic_;
}

engine::Renderer &Application::renderer() {
    return renderer_;
}

engine::UserInput &Application::userInput() {
    return userInput_;
}

void Application::keyCallback(GLFWwindow *window, int key, int scancode,
                              int action, int mods) {
    (void)window;
    (void)scancode;
    (void)mods;
    userInput_.onKey(key, action);
}

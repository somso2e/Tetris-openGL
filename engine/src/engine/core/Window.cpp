#include "Window.hpp"

#include "engine/core/Error.hpp"
#include "engine/core/UserInput.hpp"
#include "engine/graphics/Renderer.hpp"
#include "engine/utils/logging.hpp"

#include <stb/stb_image.h>

#include <string>

namespace engine {

Window::Window() = default;

Window::~Window() {
    if (handle_) {
        glfwDestroyWindow(handle_);
    }
    if (glfwInitialized_) {
        glfwTerminate();
    }
}

int Window::init(int width, int height, const char *title) {
    if (!glfwInit()) {
        log("GLFW initialization failed");
        return -1;
    } else {
        log("GLFW initialized");
    }
    glfwInitialized_ = true;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef _DEBUG
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
#endif  // _DEBUG

    handle_ = glfwCreateWindow(width, height, title, NULL, NULL);

    if (!handle_) {
        log("Window context creation failed");
        return -1;
    } else {
        log("Window created successfully");
    }

    glfwSetWindowAspectRatio(handle_, 16, 9);
    glfwSetWindowSizeLimits(handle_, 1280, 720, GLFW_DONT_CARE, GLFW_DONT_CARE);

    glfwMakeContextCurrent(handle_);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        log("Failed to initialize GLAD");
        return -1;
    } else {
        log("GLAD loaded successfully");
    }
    glViewport(0, 0, width, height);

#ifdef _DEBUG

    auto glVersion =
        std::string(reinterpret_cast<const char *>(glGetString(GL_VERSION)));
    log("OpenGL Version: " + glVersion);
    auto GPUdetail =
        std::string(reinterpret_cast<const char *>(glGetString(GL_RENDERER)));
    log("GPU detail: " + GPUdetail);

    glDebugMessageCallback(messageCallback, 0);
#endif  // _DEBUG

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glfwSetWindowSizeCallback(handle_, windowSizeCallback);
    glfwSwapInterval(1);

    return 0;
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(handle_);
}

void Window::swapBuffers() {
    glfwSwapBuffers(handle_);
}

void Window::pollEvents() {
    glfwPollEvents();
}

void Window::attachInput() {
    glfwSetKeyCallback(handle_,
                       [](GLFWwindow *, int key, int, int action, int) {
                           userInput().onKey(key, action);
                       });
    glfwSetMouseButtonCallback(handle_,
                               [](GLFWwindow *, int button, int action, int) {
                                   userInput().onMouseButton(button, action);
                               });
    glfwSetCursorPosCallback(
        handle_, [](GLFWwindow *window, double x, double y) {
            int width, height;
            glfwGetWindowSize(window, &width, &height);
            if (width == 0 || height == 0) {
                return;
            }
            // Objects are placed in the renderer's fixed size, not in window units
            userInput().onMouseMove(x * Renderer::WINDOW_WIDTH / width,
                                    y * Renderer::WINDOW_HEIGHT / height);
        });
}

void Window::setIcon(const char *iconFilePath) {
    GLFWimage iconImage[1];

    iconImage[0].pixels =
        stbi_load(iconFilePath, &iconImage->width, &iconImage->height, 0, 4);
    if (!iconImage[0].pixels) {
        log("[ERROR](Texture) Icon file " + std::string(iconFilePath) +
            " could not be loaded.");
        return;
    }
    glfwSetWindowIcon(handle_, 1, iconImage);
    stbi_image_free(iconImage[0].pixels);
}

void Window::windowSizeCallback(GLFWwindow *window, int width, int height) {
    (void)window;
    glViewport(0, 0, width, height);
}

GLFWwindow *Window::getHandle() const {
    return handle_;
}

}  // namespace engine

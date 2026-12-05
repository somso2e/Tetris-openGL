#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace engine {

class Window final {
public:
    Window();
    ~Window();

    // Initializes GLFW, creates the window and loads OpenGL.
    // Returns 0 on success, -1 on failure.
    int init(int width, int height, const char *title);

    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();

    GLFWwindow *getHandle() const;

    // Call after init()
    void setIcon(const char *iconFilePath);

private:
    static void windowSizeCallback(GLFWwindow *window, int width, int height);

    GLFWwindow *handle_ = nullptr;
    bool glfwInitialized_ = false;
};

}  // namespace engine

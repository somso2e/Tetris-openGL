#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace engine {

class Window final {
public:
    Window();
    ~Window();

    int init(int width, int height, const char *title);

    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();

    GLFWwindow *getHandle() const;

    void setIcon(const char *iconFilePath);
    void attachInput();

private:
    static void windowSizeCallback(GLFWwindow *window, int width, int height);

    GLFWwindow *handle_ = nullptr;
    bool glfwInitialized_ = false;
};

}  // namespace engine

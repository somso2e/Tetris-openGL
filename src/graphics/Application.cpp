#include "Application.hpp"

#include "GameUI.hpp"
#include "Settings.hpp"
#include "utils.hpp"

Application::Application()
    : m_Window(nullptr)
    , m_LastTime(0.0) {
}

Application::~Application() = default;

int Application::start() {
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    if (!glfwInit()) {
        utils::log("GLFW initialization failed");
        return -1;
    }
    utils::log("GLFW initialized");

    m_Window =
        glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Tetris", NULL, NULL);
    glfwSetWindowAspectRatio(m_Window, 16, 9);
    glfwSetWindowSizeLimits(m_Window, WINDOW_WIDTH, WINDOW_HEIGHT,
                            GLFW_DONT_CARE, GLFW_DONT_CARE);

    if (!m_Window) {
        utils::log("Window context creation failed");
        glfwTerminate();
        return -1;
    }
    utils::log("Window created successfully");

    glfwMakeContextCurrent(m_Window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        utils::log("Failed to initialize GLAD");
        return -1;
    }
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glfwSetWindowUserPointer(m_Window, this);

    m_Renderer.setup();
    logic.start();

    glfwSetKeyCallback(m_Window, [](GLFWwindow *w, int key, int scancode,
                                    int action, int mods) {
        static_cast<Application *>(glfwGetWindowUserPointer(w))
            ->keyCallback(w, key, scancode, action, mods);
    });
    glfwSetWindowSizeCallback(
        m_Window, [](GLFWwindow *w, int width, int height) {
            static_cast<Application *>(glfwGetWindowUserPointer(w))
                ->windowSizeCallback(w, width, height);
        });
    glfwSwapInterval(1);

    Settings::init();
    m_Ui = std::make_unique<GameUI>(this, &m_Renderer);
    m_Ui->init();
    m_LastTime = glfwGetTime();
    utils::log("Game successfully initiated.");
    return 0;
}

void Application::runForever() {
    while (isRunning()) {
        update();
    }
}

bool Application::isRunning() {
    if (!m_Window) return false;
    return !glfwWindowShouldClose(m_Window);
}

void Application::update() {
    double currentTime = glfwGetTime();
    double dt = currentTime - m_LastTime;
    m_LastTime = currentTime;

    m_Ui->processInput();
    m_Ui->update();

    if (state == AppState::ACTIVE) {
        logic.update(dt);
        if (logic.isGameOver()) {
            state = AppState::GAME_OVER;
            m_Ui->recordData();
        } else if (logic.getState() == core::GameState::YOU_WON) {
            state = AppState::YOU_WON;
            m_Ui->recordData();
        }
    }

    m_Renderer.getRenderer()->beginBatch();
    m_Ui->render();
    m_Renderer.getRenderer()->endBatch();
    m_Renderer.getRenderer()->flush();

    glfwSwapBuffers(m_Window);
    glfwPollEvents();
}

void Application::shutdown() {
    if (m_Window) {
        glfwDestroyWindow(m_Window);
        m_Window = nullptr;
    }
    m_Renderer.shutdown();
    glfwTerminate();
}

void Application::keyCallback(GLFWwindow *window, int key, int scancode,
                              int action, int mods) {
    (void)scancode;
    (void)mods;
    (void)window;
    if (key >= 0 && key < 350 && m_Ui) {
        m_Ui->keys[key] = (action == GLFW_PRESS || action == GLFW_REPEAT);
        if (action == GLFW_RELEASE) {
            m_Ui->keysProcessed[key] = false;
        }
    }
}

void Application::windowSizeCallback(GLFWwindow *window, int width,
                                     int height) {
    (void)window;
    glViewport(0, 0, width, height);
}

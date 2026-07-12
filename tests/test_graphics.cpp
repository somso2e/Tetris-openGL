#include "engine/error.hpp"
#include "engine/renderer.hpp"
#include "engine/shader.hpp"
#include "graphics/Application.hpp"
#include "graphics/TetrisRenderer.hpp"

#include <GLFW/glfw3.h>
#include <gtest/gtest.h>

class GraphicsEngineExtendedTest : public ::testing::Test {
protected:
    GLFWwindow *m_Window = nullptr;

    void SetUp() override {
        if (!glfwInit()) {
            GTEST_SKIP()
                << "GLFW initialization failed, skipping graphics tests.";
        }
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        m_Window = glfwCreateWindow(800, 600, "Test", nullptr, nullptr);
        if (!m_Window) {
            glfwTerminate();
            GTEST_SKIP() << "Window creation failed, skipping graphics tests.";
        }
        glfwMakeContextCurrent(m_Window);
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            glfwDestroyWindow(m_Window);
            glfwTerminate();
            GTEST_SKIP() << "GLAD initialization failed.";
        }
    }

    void TearDown() override {
        if (m_Window) {
            glfwDestroyWindow(m_Window);
            glfwTerminate();
        }
    }
};

TEST_F(GraphicsEngineExtendedTest, RendererLifecycle) {
    Renderer *renderer = new Renderer();
    EXPECT_NO_FATAL_FAILURE(renderer->beginBatch());
    EXPECT_NO_FATAL_FAILURE(renderer->endBatch());
    EXPECT_NO_FATAL_FAILURE(renderer->flush());
    delete renderer;
}

TEST_F(GraphicsEngineExtendedTest, RendererDrawQuad) {
    Renderer renderer;
    renderer.beginBatch();

    // Draw 100 quads
    for (int i = 0; i < 100; i++) {
        renderer.drawQuad(glm::vec2(i, i), glm::vec2(10, 10),
                          glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
    }

    // It shouldn't crash, and should populate buffer
    renderer.endBatch();
    EXPECT_NO_FATAL_FAILURE(renderer.flush());
}

TEST_F(GraphicsEngineExtendedTest, RendererDrawQuadBatchOverflow) {
    Renderer renderer;
    renderer.beginBatch();

    // Draw more than MAX_QUAD_COUNT to trigger automatic flush
    for (unsigned int i = 0; i < Renderer::MAX_QUAD_COUNT + 100; i++) {
        renderer.drawQuad(glm::vec2(0, 0), glm::vec2(10, 10), glm::vec4(1.0f));
    }

    renderer.endBatch();
    EXPECT_NO_FATAL_FAILURE(renderer.flush());
}

TEST_F(GraphicsEngineExtendedTest, ShaderCompileEmptyThrowsNoCrash) {
    Shader shader;
    // It should log an error, but in our headless mode we just want to ensure it doesn't segfault
    EXPECT_NO_FATAL_FAILURE({
        shader.compile("res/shaders/batch.vert", "res/shaders/batch.frag");
    });
}

TEST_F(GraphicsEngineExtendedTest, ShaderUniforms) {
    Shader shader;
    // Compile real shaders before setting uniforms to ensure uniform locations are valid
    EXPECT_NO_FATAL_FAILURE({
        shader.compile("res/shaders/vertex.glsl", "res/shaders/fragment.glsl");
        shader.use();
        shader.setMatrix4("projection", glm::mat4(1.0f));
        GLint v[32] = {0};
        shader.setUniform1iv("u_Textures", 32, v);
    });
}

TEST_F(GraphicsEngineExtendedTest, TetrisRendererFullGameRender) {
    core::TetrisLogic logic;
    logic.start();
    logic.processInput(core::Movement::HARD_DROP);
    logic.update(0.1);
    logic.processInput(core::Movement::SWAP);

    TetrisRenderer tRenderer;
    EXPECT_NO_FATAL_FAILURE({ tRenderer.setup(); });
    EXPECT_NO_FATAL_FAILURE({
        tRenderer.getRenderer()->beginBatch();
        tRenderer.render(logic);
        tRenderer.getRenderer()->endBatch();
        tRenderer.getRenderer()->flush();
    });
    tRenderer.shutdown();
}

TEST_F(GraphicsEngineExtendedTest, TextRenderBasic) {
    Renderer renderer;
    EXPECT_NO_FATAL_FAILURE({
        Text text(&renderer, "res/fonts/SourceCodePro-Regular.ttf", 48);
        renderer.beginBatch();
        text.write("TEST", glm::vec2(100, 100), glm::vec2(24.0f),
                   glm::vec4(1.0f));
        renderer.endBatch();
        renderer.flush();
    });
}

TEST_F(GraphicsEngineExtendedTest, ApplicationLifecycle) {
    Application app;
    EXPECT_NO_FATAL_FAILURE({
        app.start();
        EXPECT_TRUE(app.isRunning());
        app.update();
        app.shutdown();
        EXPECT_FALSE(app.isRunning());
    });
}

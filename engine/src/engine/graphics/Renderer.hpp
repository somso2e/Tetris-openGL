#pragma once

#include "Color.hpp"
#include "Shader.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <array>

namespace engine {

class Renderer final {
public:
    Renderer();
    ~Renderer();

    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;

    void init();

    void beginBatch();
    void endBatch();
    void flush();

    GLuint loadTexture(const char *imageFilePath);
    void drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                  const glm::vec4 &color, GLuint textureID);

    void drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                  const glm::vec4 &color);

    void drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                  GLuint textureID);

    void drawOutline(const glm::vec2 &position, const glm::vec2 &size,
                     float thickness, const glm::vec4 &color);

    static const uint32_t MAX_QUAD_COUNT = 1000;
    static const uint32_t MAX_VERTEX_COUNT = MAX_QUAD_COUNT * 4;
    static const uint32_t MAX_INDEX_COUNT = MAX_QUAD_COUNT * 6;
    static const uint8_t MAX_TEXTURE_COUNT = 32;

    static constexpr float WINDOW_WIDTH = 1280.0;
    static constexpr float WINDOW_HEIGHT = 720.0;
    static constexpr glm::vec2 WINDOW_SIZE =
        glm::vec2(WINDOW_WIDTH, WINDOW_HEIGHT);

private:
    friend class Font;
    struct Vertex {
        glm::vec2 position;
        glm::vec4 color;
        glm::vec2 texCoords;
        float texIndex;
        float isText;
    };

    bool initilized_ = false;

    Shader shader_;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ibo_ = 0;

    uint32_t indexCount_ = 0;

    Vertex *buffer_ = nullptr;
    Vertex *bufferPtr_ = nullptr;

    GLuint whiteTextureID_ = 0;
    uint32_t whiteTextureSlot_ = 0;

    std::array<uint32_t, MAX_TEXTURE_COUNT> textureSlots_{0};
    uint32_t textureSlotIndex_ = 1;

    GLint maxWidth_;
};

// The renderer used by engine::renderer(). The caller keeps ownership, and
// must clear it with nullptr before the renderer is destroyed.
void setCurrentRenderer(Renderer *renderer);
Renderer &renderer();

}  // namespace engine

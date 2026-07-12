#pragma once

#include "core/Tetromino.hpp"
#include "shader.hpp"

#include <freetype2/ft2build.h>
#include <stb/stb_image.h>

#include <string>
#include <memory>
#include FT_FREETYPE_H
#include <array>
constexpr float WINDOW_HEIGHT = 720.0f;
constexpr float WINDOW_WIDTH = 1280.0f;

class Renderer {
public:
    Renderer();
    ~Renderer();
    void shutdown();

    void beginBatch();
    void endBatch();
    void flush();
    GLuint loadTexture(const std::string &imageFilePath);

    void drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                  const glm::vec4 &color, GLuint textureID);

    void drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                  const glm::vec4 &color);

    static const uint32_t MAX_QUAD_COUNT = 1000;
    static const uint32_t MAX_VERTEX_COUNT = MAX_QUAD_COUNT * 4;
    static const uint32_t MAX_INDEX_COUNT = MAX_QUAD_COUNT * 6;
    static const uint8_t MAX_TEXTURE_COUNT = 32;

    struct Vertex {
        glm::vec2 position;
        glm::vec4 color;
        glm::vec2 texCoords;
        float texIndex;
        float isText;
    };

private:
    GLuint m_WhiteTextureId = 0;

    Shader m_QuadShader;
    GLuint m_Vao = 0;
    GLuint m_Vbo = 0;
    GLuint m_Ibo = 0;

    uint32_t m_IndexCount = 0;

    std::unique_ptr<Vertex[]> m_Buffer;
    Vertex *m_BufferPtr = nullptr;

    uint32_t m_WhiteTextureSlot = 0;

    std::array<uint32_t, MAX_TEXTURE_COUNT> m_TextureSlots{0};
    uint32_t m_TextureSlotIndex = 1;

    GLint m_Maxwidth;

private:
    Renderer(const Renderer &) = delete;
    Renderer(Renderer &&) = delete;
    friend class Text;
};

class Text {
public:
    Text(Renderer *renderer, const char *fontFilePath, int height);
    enum class HorizontalAlignment {
        LEFT,
        CENTER,
        RIGHT,
    };
    enum class VerticalAlignment {
        TOP,
        CENTER,
        BOTTOM,
    };
    void write(
        const std::string &text, glm::vec2 position, glm::vec2 size,
        const glm::vec4 &color,
        HorizontalAlignment horizontalAlignment = HorizontalAlignment::LEFT,
        VerticalAlignment verticalAlignment = VerticalAlignment::TOP);

private:
    Renderer *m_Renderer;
    float m_TextureIndex;

    unsigned int m_TextureWidth = 0;
    unsigned int m_TextureHeight = 0;

    struct {
        glm::vec2 advance;

        float bitmapW;
        float bitmapH;

        float bitmapL;
        float bitmapT;
        glm::vec2 textureOffset;
    } m_Characters[128];

    float m_Height = 0.0f;
};

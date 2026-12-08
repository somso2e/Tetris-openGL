#include "Renderer.hpp"

#include "engine/utils/logging.hpp"

#include <dlfcn.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stb/stb_image.h>

#include <cassert>
#include <filesystem>
#include <system_error>

namespace engine {

namespace {

    // Folder of the engine library file. CMake copies the engine's res/ next to
    // it, so the shaders are found wherever the program is started from.
    std::filesystem::path engineDir() {
        Dl_info info;
        if (dladdr(reinterpret_cast<void *>(&engineDir), &info) &&
            info.dli_fname) {
            std::error_code error;
            const auto path = std::filesystem::canonical(info.dli_fname, error);
            if (!error) {
                return path.parent_path();
            }
        }
        log("[ERROR](Renderer) Could not find the engine library folder");
        return std::filesystem::current_path();
    }

}  // namespace

Renderer::Renderer() = default;

void Renderer::init() {
    const auto shaders = engineDir() / "res" / "shaders";
    shader_.compile((shaders / "vertex.glsl").string(),
                    (shaders / "fragment.glsl").string());
    shader_.use();
    GLint samplers[MAX_TEXTURE_COUNT];
    for (int i = 0; i < MAX_TEXTURE_COUNT; i++) {
        samplers[i] = i;
    }
    shader_.setUniform1iv("uTextures", MAX_TEXTURE_COUNT, samplers);

    // Set vertex attributes
    buffer_ = new Vertex[MAX_VERTEX_COUNT];

    glCreateVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    glCreateBuffers(1, &vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, MAX_VERTEX_COUNT * sizeof(Vertex), nullptr,
                 GL_DYNAMIC_DRAW);

    glEnableVertexArrayAttrib(vao_, 0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, position));

    glEnableVertexArrayAttrib(vao_, 1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, color));

    glEnableVertexArrayAttrib(vao_, 2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, texCoords));

    glEnableVertexArrayAttrib(vao_, 3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, texIndex));

    glEnableVertexArrayAttrib(vao_, 4);
    glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, isText));

    // Set Indices
    uint32_t indices[MAX_INDEX_COUNT]{0};
    uint32_t offset = 0;
    for (uint32_t i = 0; i < MAX_INDEX_COUNT; i += 6) {
        indices[i + 0] = 0 + offset;
        indices[i + 1] = 1 + offset;
        indices[i + 2] = 2 + offset;

        indices[i + 3] = 2 + offset;
        indices[i + 4] = 3 + offset;
        indices[i + 5] = 0 + offset;
        offset += 4;
    }
    glCreateBuffers(1, &ibo_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
                 GL_STATIC_DRAW);

    //Set default white texture
    glCreateTextures(GL_TEXTURE_2D, 1, &whiteTextureID_);
    glBindTexture(GL_TEXTURE_2D, whiteTextureID_);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    uint32_t whiteColor = 0xFFFFFFFF;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 &whiteColor);

    textureSlots_[0] = whiteTextureID_;

    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxWidth_);

    initilized_ = true;
}

Renderer::~Renderer() {
    if (!initilized_) {
        return;
    }
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &vbo_);
    glDeleteBuffers(1, &ibo_);

    for (auto i = 0; i < MAX_TEXTURE_COUNT; i++)
        glDeleteTextures(1, &textureSlots_[i]);

    delete[] buffer_;
}

void Renderer::beginBatch() {
    glClearColor(0.0546f, 0.0546f, 0.0546f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader_.use();
    bufferPtr_ = buffer_;
}

void Renderer::endBatch() {
    const glm::mat4 projection =
        glm::ortho(0.0f, static_cast<float>(WINDOW_WIDTH),
                   static_cast<float>(WINDOW_HEIGHT), 0.0f, 0.0f, 1.0f);
    shader_.setMatrix4("projection", projection);

    GLsizeiptr size = (uint8_t *)bufferPtr_ - (uint8_t *)buffer_;
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, size, buffer_);
}

void Renderer::drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                        const glm::vec4 &color, GLuint textureID) {
    if (indexCount_ >= MAX_INDEX_COUNT || textureSlotIndex_ > 31) {
        endBatch();
        flush();
        beginBatch();
    }
    float textureIndex = 0.0f;
    if (textureID != whiteTextureID_) {
        for (uint32_t i = 0; i < textureSlotIndex_; i++) {
            if (textureSlots_[i] == textureID) {
                textureIndex = (float)i;
                break;
            }
        }
        if (textureIndex == 0.0f) {
            textureIndex = (float)textureSlotIndex_;
            textureSlots_[textureSlotIndex_] = textureID;
            textureSlotIndex_++;
        }
    }

    bufferPtr_->position = {position.x, position.y};
    bufferPtr_->color = color;
    bufferPtr_->texCoords = {0.0f, 0.0f};
    bufferPtr_->texIndex = textureIndex;
    bufferPtr_->isText = 0.0f;
    bufferPtr_++;

    bufferPtr_->position = {position.x + size.x, position.y};
    bufferPtr_->color = color;
    bufferPtr_->texCoords = {1.0f, 0.0f};
    bufferPtr_->texIndex = textureIndex;
    bufferPtr_->isText = 0.0f;
    bufferPtr_++;

    bufferPtr_->position = {position.x + size.x, position.y + size.y};
    bufferPtr_->color = color;
    bufferPtr_->texCoords = {1.0f, 1.0f};
    bufferPtr_->texIndex = textureIndex;
    bufferPtr_->isText = 0.0f;
    bufferPtr_++;

    bufferPtr_->position = {position.x, position.y + size.y};
    bufferPtr_->color = color;
    bufferPtr_->texCoords = {0.0f, 1.0f};
    bufferPtr_->texIndex = textureIndex;
    bufferPtr_->isText = 0.0f;
    bufferPtr_++;

    indexCount_ += 6;
}

void Renderer::drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                        const glm::vec4 &color) {
    drawQuad(position, size, color, whiteTextureID_);
}
void Renderer::drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                        GLuint textureID) {
    drawQuad(position, size, color::WHITE, textureID);
}

void Renderer::drawOutline(const glm::vec2 &position, const glm::vec2 &size,
                           float thickness, const glm::vec4 &color) {
    const glm::vec2 horizontal(size.x, thickness);
    const glm::vec2 vertical(thickness, size.y);
    drawQuad(position, horizontal, color);
    drawQuad(position + glm::vec2(0.0f, size.y - thickness), horizontal, color);
    drawQuad(position, vertical, color);
    drawQuad(position + glm::vec2(size.x - thickness, 0.0f), vertical, color);
}
GLuint Renderer::loadTexture(const char *imageFilePath) {
    GLuint ID;
    int widthImg, heightImg, numColCh;

    unsigned char *bytes =
        stbi_load(imageFilePath, &widthImg, &heightImg, &numColCh, 0);
    if (!bytes) {
        log("[ERROR](Texture) Image File " + std::string(imageFilePath) +
            " could not be loaded.");
    }
    glCreateTextures(GL_TEXTURE_2D, 1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    if (numColCh == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, widthImg, heightImg, 0, GL_RGB,
                     GL_UNSIGNED_BYTE, bytes);
    } else if (numColCh == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, widthImg, heightImg, 0, GL_RGBA,
                     GL_UNSIGNED_BYTE, bytes);
    } else {
        log("[ERROR](Texture) Invalid image type");
    }

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(bytes);
    return ID;
}

void Renderer::flush() {
    for (uint32_t i = 0; i < textureSlotIndex_; i++) {
        glBindTextureUnit(i, textureSlots_[i]);
    }
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
    indexCount_ = 0;
}

namespace {
    Renderer *currentRenderer = nullptr;
}  // namespace

void setCurrentRenderer(Renderer *renderer) {
    currentRenderer = renderer;
}

Renderer &renderer() {
    assert(currentRenderer && "setCurrentRenderer() wasn't called");
    return *currentRenderer;
}

}  // namespace engine

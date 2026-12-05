#pragma once
#include "Renderer.hpp"

#include <glm/glm.hpp>

#include <string>

namespace engine {

class Font final {
public:
    Font(Renderer *renderer);
    void init(const std::string &path, int height);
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

    Renderer *renderer() const;

private:
    Renderer *renderer_;
    float textureIndex_;

    unsigned int textureWidth_ = 0;
    unsigned int textureHeight_ = 0;

    struct {
        glm::vec2 advance;

        float bitmapW;
        float bitmapH;

        float bitmapL;
        float bitmapT;
        glm::vec2 textureOffset;
    } characters_[128];

    float height_ = 0.0f;
};

}  // namespace engine

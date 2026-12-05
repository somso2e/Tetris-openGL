#pragma once
#include "Object.hpp"

#include <glad/glad.h>

namespace engine {

class Rectangle : public Object {
public:
    explicit Rectangle(Renderer *renderer);
    // textureID 0 means the renderer's plain white texture
    Rectangle(Renderer *renderer, const glm::vec2 &position,
              const glm::vec2 &size,
              const glm::vec4 &color = {1.0f, 1.0f, 1.0f, 1.0f},
              GLuint textureID = 0);

    void draw() override;

    // Position of the anchor point, top left by default
    Rectangle &setPosition(const glm::vec2 &position);
    Rectangle &setAnchor(AnchorPoint anchor);
    Rectangle &anchorCenter();
    Rectangle &anchorTopLeft();
    Rectangle &setSize(const glm::vec2 &size);
    Rectangle &setColor(const glm::vec4 &color);
    Rectangle &setTextureID(GLuint textureID);
    // The border is drawn outside the rectangle, its position and size stay
    // the same. A thickness of 0 means no border.
    Rectangle &setBorderThickness(float thickness);
    Rectangle &setBorderColor(const glm::vec4 &color);

    GLuint textureID() const;
    float borderThickness() const;
    const glm::vec4 &borderColor() const;

private:
    GLuint textureID_ = 0;
    float borderThickness_ = 0.0f;
    glm::vec4 borderColor_{1.0f};
};

}  // namespace engine

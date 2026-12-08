#pragma once
#include "engine/graphics/Color.hpp"
#include "Object.hpp"

#include <glad/glad.h>

namespace engine {

class Rectangle : public Object {
public:
    Rectangle() = default;

    Rectangle(const glm::vec2 &position, const glm::vec2 &size,
              const glm::vec4 &color = color::WHITE, GLuint textureID = 0);

    void draw() override;

    Rectangle &setPosition(const glm::vec2 &position);
    Rectangle &setAnchor(AnchorPoint anchor);
    Rectangle &anchorCenter();
    Rectangle &anchorTopLeft();
    Rectangle &setSize(const glm::vec2 &size);
    Rectangle &setSize(float size);
    Rectangle &setColor(const glm::vec4 &color);
    Rectangle &setTextureID(GLuint textureID);
    Rectangle &setBorderThickness(float thickness);
    Rectangle &setBorderColor(const glm::vec4 &color);
    Rectangle &setBorder(bool visible);

    GLuint textureID() const;
    float borderThickness() const;
    const glm::vec4 &borderColor() const;

private:
    GLuint textureID_ = 0;
    float borderThickness_ = 0.0f;
    glm::vec4 borderColor_{1.0f};
    bool border_ = true;
};

}  // namespace engine

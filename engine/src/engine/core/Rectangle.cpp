#include "Rectangle.hpp"

#include "engine/graphics/Renderer.hpp"

namespace engine {

Rectangle::Rectangle(Renderer *renderer)
    : Object(renderer) {
}

Rectangle::Rectangle(Renderer *renderer, const glm::vec2 &position,
                     const glm::vec2 &size, const glm::vec4 &color,
                     GLuint textureID)
    : Object(renderer)
    , textureID_(textureID) {
    position_ = position;
    size_ = size;
    color_ = color;
}

void Rectangle::draw() {
    const glm::vec2 position = topLeft();

    if (borderThickness_ > 0.0f) {
        // A bigger rectangle behind this one, the part sticking out is the
        // border
        renderer_->drawQuad(position - glm::vec2(borderThickness_),
                            size_ + glm::vec2(borderThickness_ * 2.0f),
                            borderColor_);
    }
    if (textureID_ != 0) {
        renderer_->drawQuad(position, size_, color_, textureID_);
    } else {
        renderer_->drawQuad(position, size_, color_);
    }
}

Rectangle &Rectangle::setPosition(const glm::vec2 &position) {
    position_ = position;
    return *this;
}

Rectangle &Rectangle::setAnchor(AnchorPoint anchor) {
    anchor_ = anchor;
    return *this;
}

Rectangle &Rectangle::anchorCenter() {
    return setAnchor(AnchorPoint::CENTER);
}

Rectangle &Rectangle::anchorTopLeft() {
    return setAnchor(AnchorPoint::TOP_LEFT);
}

Rectangle &Rectangle::setSize(const glm::vec2 &size) {
    size_ = size;
    return *this;
}

Rectangle &Rectangle::setColor(const glm::vec4 &color) {
    color_ = color;
    return *this;
}

Rectangle &Rectangle::setTextureID(GLuint textureID) {
    textureID_ = textureID;
    return *this;
}

Rectangle &Rectangle::setBorderThickness(float thickness) {
    borderThickness_ = thickness;
    return *this;
}

Rectangle &Rectangle::setBorderColor(const glm::vec4 &color) {
    borderColor_ = color;
    return *this;
}

GLuint Rectangle::textureID() const {
    return textureID_;
}

float Rectangle::borderThickness() const {
    return borderThickness_;
}

const glm::vec4 &Rectangle::borderColor() const {
    return borderColor_;
}

}  // namespace engine

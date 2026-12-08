#include "Object.hpp"

#include "engine/core/UserInput.hpp"
#include "engine/graphics/Renderer.hpp"

#include <glm/vector_relational.hpp>

namespace engine {

namespace {
    glm::vec2 anchorFactor(Object::AnchorPoint anchor) {
        switch (anchor) {
            using enum Object::AnchorPoint;
            case TOP_LEFT:
                return {0.0f, 0.0f};
            case TOP_MIDDLE:
                return {0.5f, 0.0f};
            case TOP_RIGHT:
                return {1.0f, 0.0f};
            case CENTER_LEFT:
                return {0.0f, 0.5f};
            case CENTER:
                return {0.5f, 0.5f};
            case CENTER_RIGHT:
                return {1.0f, 0.5f};
            case BOTTOM_LEFT:
                return {0.0f, 1.0f};
            case BOTTOM_MIDDLE:
                return {0.5f, 1.0f};
            case BOTTOM_RIGHT:
                return {1.0f, 1.0f};
        }
        return {0.0f, 0.0f};
    }
}  // namespace

Object::~Object() = default;

const glm::vec2 &Object::position() const {
    return position_;
}

const glm::vec2 &Object::size() const {
    return size_;
}

const glm::vec4 &Object::color() const {
    return color_;
}

Object::AnchorPoint Object::anchor() const {
    return anchor_;
}

bool Object::isHovered() const {
    auto pos = userInput().mousePos();
    auto tl = topLeft();
    auto br = tl + size();
    return glm::all(glm::greaterThanEqual(pos, tl)) &&
           glm::all(glm::greaterThanEqual(br, pos));
};

bool Object::leftClicked() const {
    return isHovered() && userInput().isLeftMousePressed();
};
bool Object::rightClicked() const {
    return isHovered() && userInput().isRightMousePressed();
};

glm::vec2 Object::topLeft() const {
    return position_ - size_ * anchorFactor(anchor_);
}

}  // namespace engine

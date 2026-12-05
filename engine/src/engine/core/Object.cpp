#include "Object.hpp"

namespace engine {

namespace {
    // Where the anchor point is inside the object, as a fraction of its size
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

Object::Object(Renderer *renderer)
    : renderer_(renderer) {
}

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

glm::vec2 Object::topLeft() const {
    return position_ - size_ * anchorFactor(anchor_);
}

}  // namespace engine

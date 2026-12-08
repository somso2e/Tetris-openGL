#pragma once
#include <glm/glm.hpp>

namespace engine {

class Renderer;

class Object {
public:
    enum class AnchorPoint {
        TOP_LEFT,
        TOP_MIDDLE,
        TOP_RIGHT,
        CENTER_LEFT,
        CENTER,
        CENTER_RIGHT,
        BOTTOM_LEFT,
        BOTTOM_MIDDLE,
        BOTTOM_RIGHT,
    };

    virtual ~Object();

    virtual void draw() = 0;

    const glm::vec2 &position() const;
    const glm::vec2 &size() const;
    const glm::vec4 &color() const;
    AnchorPoint anchor() const;

    bool isHovered() const;
    bool leftClicked() const;
    bool rightClicked() const;

protected:
    glm::vec2 topLeft() const;

    glm::vec2 position_{0.0f};
    glm::vec2 size_{0.0f};
    glm::vec4 color_{1.0f};
    AnchorPoint anchor_ = AnchorPoint::TOP_LEFT;
};

}  // namespace engine

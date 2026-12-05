#pragma once
#include "Label.hpp"
#include "Object.hpp"
#include "Rectangle.hpp"

#include <memory>
#include <string>

namespace engine {

// A rectangle with a label inside it. The label is placed automatically based
// on the box's position, size, padding and the text alignment (centered by
// default).
class LabeledBox : public Object {
public:
    explicit LabeledBox(Font *font);
    explicit LabeledBox(const std::unique_ptr<Font> &font);

    void draw() override;

    // Box
    // Position of the anchor point, top left by default
    LabeledBox &setPosition(const glm::vec2 &position);
    LabeledBox &setAnchor(AnchorPoint anchor);
    LabeledBox &anchorCenter();
    LabeledBox &anchorTopLeft();
    LabeledBox &setSize(const glm::vec2 &size);
    // Space between the outer edge of the box and the drawn background
    LabeledBox &setPadding(float padding);
    LabeledBox &setColor(const glm::vec4 &color);
    LabeledBox &setTextureID(GLuint textureID);
    // Drawn around the background, outward from it
    LabeledBox &setBorderThickness(float thickness);
    LabeledBox &setBorderColor(const glm::vec4 &color);

    // Text
    LabeledBox &setFont(Font *font);
    LabeledBox &setFont(const std::unique_ptr<Font> &font);
    LabeledBox &setText(const std::string &text);
    LabeledBox &setTextSize(const glm::vec2 &size);
    LabeledBox &setTextColor(const glm::vec4 &color);
    LabeledBox &setHorizontalAlignment(Font::HorizontalAlignment hAlign);
    LabeledBox &setVerticalAlignment(Font::VerticalAlignment vAlign);

    float padding() const;

    Label &label();
    const Label &label() const;
    Rectangle &background();
    const Rectangle &background() const;

private:
    // Recomputes the background and label positions
    void updateLayout();

    Label label_;
    Rectangle background_;
    float padding_ = 0.0f;
};

}  // namespace engine

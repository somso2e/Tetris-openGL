#pragma once
#include "Label.hpp"
#include "Object.hpp"
#include "Rectangle.hpp"

#include <memory>
#include <string>

namespace engine {

class LabeledBox : public Object {
public:
    explicit LabeledBox(Font *font = nullptr);

    void draw() override;

    LabeledBox &setPosition(const glm::vec2 &position);
    LabeledBox &setAnchor(AnchorPoint anchor);
    LabeledBox &anchorCenter();
    LabeledBox &anchorTopLeft();
    LabeledBox &setSize(const glm::vec2 &size);
    LabeledBox &setPadding(float padding);
    LabeledBox &setColor(const glm::vec4 &color);
    LabeledBox &setTextureID(GLuint textureID);
    LabeledBox &setBorderThickness(float thickness);
    LabeledBox &setBorderColor(const glm::vec4 &color);
    LabeledBox &setBorder(bool visible);

    LabeledBox &setFont(Font *font);
    LabeledBox &setFont(const std::unique_ptr<Font> &font);
    LabeledBox &setText(const std::string &text);
    LabeledBox &setTextSize(const glm::vec2 &size);
    LabeledBox &setTextSize(float size);
    LabeledBox &setTextColor(const glm::vec4 &color);
    LabeledBox &setHorizontalAlignment(Font::HorizontalAlignment hAlign);
    LabeledBox &setVerticalAlignment(Font::VerticalAlignment vAlign);

    float padding() const;

    Label &label();
    const Label &label() const;
    Rectangle &background();
    const Rectangle &background() const;

private:
    void updateLayout();

    Label label_;
    Rectangle background_;
    float padding_ = 0.0f;
};

}  // namespace engine

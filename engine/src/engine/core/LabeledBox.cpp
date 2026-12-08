#include "LabeledBox.hpp"

namespace engine {

LabeledBox::LabeledBox(Font *font)
    : label_(font)
    , background_() {
    label_.setHorizontalAlignment(Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(Font::VerticalAlignment::CENTER);
}

void LabeledBox::draw() {
    background_.draw();
    label_.draw();
}

void LabeledBox::updateLayout() {
    const glm::vec2 innerPosition = topLeft() + glm::vec2(padding_);
    const glm::vec2 innerSize = size_ - glm::vec2(padding_) * 2.0f;
    background_.setPosition(innerPosition).setSize(innerSize);

    glm::vec2 labelPosition = innerPosition + innerSize / 2.0f;
    switch (label_.horizontalAlignment()) {
        case Font::HorizontalAlignment::LEFT:
            labelPosition.x = innerPosition.x;
            break;
        case Font::HorizontalAlignment::CENTER:
            break;
        case Font::HorizontalAlignment::RIGHT:
            labelPosition.x = innerPosition.x + innerSize.x;
            break;
    }
    switch (label_.verticalAlignment()) {
        case Font::VerticalAlignment::TOP:
            labelPosition.y = innerPosition.y;
            break;
        case Font::VerticalAlignment::CENTER:
            break;
        case Font::VerticalAlignment::BOTTOM:
            labelPosition.y = innerPosition.y + innerSize.y;
            break;
    }
    label_.setPosition(labelPosition);
}

LabeledBox &LabeledBox::setPosition(const glm::vec2 &position) {
    position_ = position;
    updateLayout();
    return *this;
}

LabeledBox &LabeledBox::setAnchor(AnchorPoint anchor) {
    anchor_ = anchor;
    updateLayout();
    return *this;
}

LabeledBox &LabeledBox::anchorCenter() {
    return setAnchor(AnchorPoint::CENTER);
}

LabeledBox &LabeledBox::anchorTopLeft() {
    return setAnchor(AnchorPoint::TOP_LEFT);
}

LabeledBox &LabeledBox::setSize(const glm::vec2 &size) {
    size_ = size;
    updateLayout();
    return *this;
}

LabeledBox &LabeledBox::setPadding(float padding) {
    padding_ = padding;
    updateLayout();
    return *this;
}

LabeledBox &LabeledBox::setColor(const glm::vec4 &color) {
    color_ = color;
    background_.setColor(color);
    return *this;
}

LabeledBox &LabeledBox::setTextureID(GLuint textureID) {
    background_.setTextureID(textureID);
    return *this;
}

LabeledBox &LabeledBox::setBorderThickness(float thickness) {
    background_.setBorderThickness(thickness);
    return *this;
}

LabeledBox &LabeledBox::setBorderColor(const glm::vec4 &color) {
    background_.setBorderColor(color);
    return *this;
}
LabeledBox &LabeledBox::setBorder(bool active) {
    background_.setBorder(active);
    return *this;
}

LabeledBox &LabeledBox::setFont(Font *font) {
    label_.setFont(font);
    return *this;
}

LabeledBox &LabeledBox::setFont(const std::unique_ptr<Font> &font) {
    return setFont(font.get());
}

LabeledBox &LabeledBox::setText(const std::string &text) {
    label_.setText(text);
    return *this;
}

LabeledBox &LabeledBox::setTextSize(const glm::vec2 &size) {
    label_.setSize(size);
    return *this;
}
LabeledBox &LabeledBox::setTextSize(float size) {
    label_.setSize(glm::vec2(size));
    return *this;
}

LabeledBox &LabeledBox::setTextColor(const glm::vec4 &color) {
    label_.setColor(color);
    return *this;
}

LabeledBox &LabeledBox::setHorizontalAlignment(
    Font::HorizontalAlignment hAlign) {
    label_.setHorizontalAlignment(hAlign);
    updateLayout();
    return *this;
}

LabeledBox &LabeledBox::setVerticalAlignment(Font::VerticalAlignment vAlign) {
    label_.setVerticalAlignment(vAlign);
    updateLayout();
    return *this;
}

float LabeledBox::padding() const {
    return padding_;
}

Label &LabeledBox::label() {
    return label_;
}

const Label &LabeledBox::label() const {
    return label_;
}

Rectangle &LabeledBox::background() {
    return background_;
}

const Rectangle &LabeledBox::background() const {
    return background_;
}

}  // namespace engine

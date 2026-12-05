#include "Label.hpp"

namespace engine {

Label::Label(Font *font)
    : Object(font->renderer())
    , font_(font) {
}

Label::Label(const std::unique_ptr<Font> &font)
    : Label(font.get()) {
}

Label::Label(const std::unique_ptr<Font> &font, const std::string &text,
             const glm::vec2 &position, const glm::vec2 &size,
             const glm::vec4 &color, Font::HorizontalAlignment hAlign,
             Font::VerticalAlignment vAlign)
    : Object(font->renderer())
    , font_(font.get())
    , text_(text)
    , hAlign_(hAlign)
    , vAlign_(vAlign) {
    position_ = position;
    size_ = size;
    color_ = color;
}

void Label::draw() {
    font_->write(text_, position_, size_, color_, hAlign_, vAlign_);
}

Label &Label::setFont(Font *font) {
    font_ = font;
    renderer_ = font->renderer();
    return *this;
}

Label &Label::setFont(const std::unique_ptr<Font> &font) {
    return setFont(font.get());
}

Label &Label::setText(const std::string &text) {
    text_ = text;
    return *this;
}

Label &Label::setPosition(const glm::vec2 &position) {
    position_ = position;
    return *this;
}

Label &Label::setSize(const glm::vec2 &size) {
    size_ = size;
    return *this;
}

Label &Label::setColor(const glm::vec4 &color) {
    color_ = color;
    return *this;
}

Label &Label::setHorizontalAlignment(Font::HorizontalAlignment hAlign) {
    hAlign_ = hAlign;
    return *this;
}

Label &Label::setVerticalAlignment(Font::VerticalAlignment vAlign) {
    vAlign_ = vAlign;
    return *this;
}

Font *Label::font() const {
    return font_;
}

const std::string &Label::text() const {
    return text_;
}

Font::HorizontalAlignment Label::horizontalAlignment() const {
    return hAlign_;
}

Font::VerticalAlignment Label::verticalAlignment() const {
    return vAlign_;
}

}  // namespace engine

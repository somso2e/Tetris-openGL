#include "Label.hpp"

#include "engine/utils/logging.hpp"

#include <cmath>

namespace engine {

Label::Label(Font *font)
    : font_(font) {
}

Label::Label(const std::string &text, const glm::vec2 &position,
             const glm::vec2 &size, const glm::vec4 &color,
             Font::HorizontalAlignment hAlign, Font::VerticalAlignment vAlign,
             Font *font)
    : font_(font)
    , text_(text)
    , hAlign_(hAlign)
    , vAlign_(vAlign) {
    position_ = position;
    size_ = size;
    color_ = color;
}

void Label::draw() {
    assert(font_ && "Label has no font, call setFont() first");
    if (!font_) {
        return;
    }
    font_->write(text_, position_, size_, color_, hAlign_, vAlign_);
}
Label &Label::setFont(Font *font) {
    font_ = font;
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

Label &Label::setSize(float size) {
    return setSize(glm::vec2(size));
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

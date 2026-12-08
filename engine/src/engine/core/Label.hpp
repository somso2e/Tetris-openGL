#pragma once
#include "engine/graphics/Color.hpp"
#include "engine/graphics/Font.hpp"
#include "Object.hpp"

#include <glm/glm.hpp>

#include <memory>
#include <string>

namespace engine {

class Label : public Object {
public:
    explicit Label(Font *font = nullptr);

    Label(const std::string &text, const glm::vec2 &position,
          const glm::vec2 &size, const glm::vec4 &color = color::WHITE,
          Font::HorizontalAlignment hAlign = Font::HorizontalAlignment::CENTER,
          Font::VerticalAlignment vAlign = Font::VerticalAlignment::TOP,
          Font *font = nullptr);

    void draw() override;

    Label &setFont(Font *font);
    Label &setFont(const std::unique_ptr<Font> &font);
    Label &setText(const std::string &text);
    Label &setPosition(const glm::vec2 &position);
    Label &setSize(const glm::vec2 &size);
    Label &setSize(float size);
    Label &setColor(const glm::vec4 &color);
    Label &setHorizontalAlignment(Font::HorizontalAlignment hAlign);
    Label &setVerticalAlignment(Font::VerticalAlignment vAlign);

    Font *font() const;
    const std::string &text() const;
    Font::HorizontalAlignment horizontalAlignment() const;
    Font::VerticalAlignment verticalAlignment() const;

private:
    Font *font_ = nullptr;
    std::string text_;
    Font::HorizontalAlignment hAlign_ = Font::HorizontalAlignment::CENTER;
    Font::VerticalAlignment vAlign_ = Font::VerticalAlignment::TOP;
};

}  // namespace engine

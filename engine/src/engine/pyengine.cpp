#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"
#include "engine/core/Object.hpp"
#include "engine/core/Rectangle.hpp"
#include "engine/core/UserInput.hpp"
#include "engine/core/Window.hpp"
#include "engine/graphics/Color.hpp"
#include "engine/graphics/Font.hpp"
#include "engine/graphics/Renderer.hpp"
#include "engine/PybindGlm.hpp"
#include "engine/utils/utils.hpp"

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <memory>
#include <stdexcept>
#include <string>

namespace py = pybind11;

using engine::Font;
using engine::Label;
using engine::LabeledBox;
using engine::Object;
using engine::Rectangle;
using engine::Renderer;
using engine::UserInput;
using engine::Window;

namespace {

constexpr auto SELF = py::return_value_policy::reference;

void bindWindow(py::module_ &m) {
    py::class_<Window>(m, "Window")
        .def(py::init<>())
        .def(
            "init",
            [](Window &window, int width, int height,
               const std::string &title) {
                if (window.init(width, height, title.c_str())) {
                    throw std::runtime_error(
                        "Could not create the window or load OpenGL");
                }
            },
            py::arg("width"), py::arg("height"), py::arg("title"))
        .def("should_close", &Window::shouldClose)
        .def("swap_buffers", &Window::swapBuffers)
        .def("poll_events", &Window::pollEvents)
        .def(
            "set_icon",
            [](Window &window, const std::string &path) {
                window.setIcon(path.c_str());
            },
            py::arg("path"))
        .def("attach_input", &Window::attachInput,
             "Sends this window's keyboard and mouse events to user_input()");
}

void bindRenderer(py::module_ &m) {
    py::class_<Renderer> renderer(m, "Renderer");
    renderer.def(py::init<>())
        .def("init", &Renderer::init)
        .def("begin_batch", &Renderer::beginBatch)
        .def("end_batch", &Renderer::endBatch)
        .def("flush", &Renderer::flush)
        .def(
            "load_texture",
            [](Renderer &renderer, const std::string &path) {
                return renderer.loadTexture(path.c_str());
            },
            py::arg("path"))
        .def("draw_quad",
             py::overload_cast<const glm::vec2 &, const glm::vec2 &,
                               const glm::vec4 &, GLuint>(&Renderer::drawQuad),
             py::arg("position"), py::arg("size"), py::arg("color"),
             py::arg("texture_id"))
        .def("draw_quad",
             py::overload_cast<const glm::vec2 &, const glm::vec2 &,
                               const glm::vec4 &>(&Renderer::drawQuad),
             py::arg("position"), py::arg("size"), py::arg("color"))
        .def("draw_quad",
             py::overload_cast<const glm::vec2 &, const glm::vec2 &, GLuint>(
                 &Renderer::drawQuad),
             py::arg("position"), py::arg("size"), py::arg("texture_id"))
        .def("draw_outline", &Renderer::drawOutline, py::arg("position"),
             py::arg("size"), py::arg("thickness"), py::arg("color"));

    renderer.attr("WINDOW_WIDTH") = Renderer::WINDOW_WIDTH;
    renderer.attr("WINDOW_HEIGHT") = Renderer::WINDOW_HEIGHT;
    renderer.attr("WINDOW_SIZE") = py::cast(Renderer::WINDOW_SIZE);
}

void bindFont(py::module_ &m) {
    py::class_<Font> font(m, "Font");

    py::enum_<Font::HorizontalAlignment>(font, "HorizontalAlignment")
        .value("LEFT", Font::HorizontalAlignment::LEFT)
        .value("CENTER", Font::HorizontalAlignment::CENTER)
        .value("RIGHT", Font::HorizontalAlignment::RIGHT);
    py::enum_<Font::VerticalAlignment>(font, "VerticalAlignment")
        .value("TOP", Font::VerticalAlignment::TOP)
        .value("CENTER", Font::VerticalAlignment::CENTER)
        .value("BOTTOM", Font::VerticalAlignment::BOTTOM);

    font.def(py::init<>())
        .def("init", &Font::init, py::arg("path"), py::arg("height"))
        .def("write", &Font::write, py::arg("text"), py::arg("position"),
             py::arg("size"), py::arg("color"),
             py::arg_v("horizontal_alignment", Font::HorizontalAlignment::LEFT,
                       "Font.HorizontalAlignment.LEFT"),
             py::arg_v("vertical_alignment", Font::VerticalAlignment::TOP,
                       "Font.VerticalAlignment.TOP"));
}

void bindObjects(py::module_ &m) {
    py::class_<Object> object(m, "Object");

    py::enum_<Object::AnchorPoint>(object, "AnchorPoint")
        .value("TOP_LEFT", Object::AnchorPoint::TOP_LEFT)
        .value("TOP_MIDDLE", Object::AnchorPoint::TOP_MIDDLE)
        .value("TOP_RIGHT", Object::AnchorPoint::TOP_RIGHT)
        .value("CENTER_LEFT", Object::AnchorPoint::CENTER_LEFT)
        .value("CENTER", Object::AnchorPoint::CENTER)
        .value("CENTER_RIGHT", Object::AnchorPoint::CENTER_RIGHT)
        .value("BOTTOM_LEFT", Object::AnchorPoint::BOTTOM_LEFT)
        .value("BOTTOM_MIDDLE", Object::AnchorPoint::BOTTOM_MIDDLE)
        .value("BOTTOM_RIGHT", Object::AnchorPoint::BOTTOM_RIGHT);

    object.def("draw", &Object::draw)
        .def_property_readonly("position", &Object::position)
        .def_property_readonly("size", &Object::size)
        .def_property_readonly("color", &Object::color)
        .def_property_readonly("anchor", &Object::anchor);

    py::class_<Rectangle, Object>(m, "Rectangle")
        .def(py::init<>())
        .def(py::init<const glm::vec2 &, const glm::vec2 &, const glm::vec4 &,
                      GLuint>(),
             py::arg("position"), py::arg("size"),
             py::arg("color") = engine::color::WHITE, py::arg("texture_id") = 0)
        .def("set_position", &Rectangle::setPosition, SELF)
        .def("set_anchor", &Rectangle::setAnchor, SELF)
        .def("anchor_center", &Rectangle::anchorCenter, SELF)
        .def("anchor_top_left", &Rectangle::anchorTopLeft, SELF)
        .def("set_size",
             py::overload_cast<const glm::vec2 &>(&Rectangle::setSize), SELF)
        .def("set_size", py::overload_cast<float>(&Rectangle::setSize), SELF)
        .def("set_color", &Rectangle::setColor, SELF)
        .def("set_texture_id", &Rectangle::setTextureID, SELF)
        .def("set_border_thickness", &Rectangle::setBorderThickness, SELF)
        .def("set_border_color", &Rectangle::setBorderColor, SELF)
        .def_property_readonly("texture_id", &Rectangle::textureID)
        .def_property_readonly("border_thickness", &Rectangle::borderThickness)
        .def_property_readonly("border_color", &Rectangle::borderColor);

    py::class_<Label, Object>(m, "Label")
        .def(py::init<Font *>(), py::arg("font"), py::keep_alive<1, 2>())
        .def(
            py::init([](Font *font, const std::string &text,
                        const glm::vec2 &position, const glm::vec2 &size,
                        const glm::vec4 &color,
                        Font::HorizontalAlignment hAlign,
                        Font::VerticalAlignment vAlign) {
                auto label = std::make_unique<Label>(font);
                label->setText(text)
                    .setPosition(position)
                    .setSize(size)
                    .setColor(color)
                    .setHorizontalAlignment(hAlign)
                    .setVerticalAlignment(vAlign);
                return label;
            }),
            py::arg("font"), py::arg("text"), py::arg("position"),
            py::arg("size"), py::arg("color") = engine::color::WHITE,
            py::arg_v("horizontal_alignment", Font::HorizontalAlignment::CENTER,
                      "Font.HorizontalAlignment.CENTER"),
            py::arg_v("vertical_alignment", Font::VerticalAlignment::TOP,
                      "Font.VerticalAlignment.TOP"),
            py::keep_alive<1, 2>())
        .def("set_font", py::overload_cast<Font *>(&Label::setFont), SELF,
             py::keep_alive<1, 2>())
        .def("set_text", &Label::setText, SELF)
        .def("set_position", &Label::setPosition, SELF)
        .def("set_size", py::overload_cast<const glm::vec2 &>(&Label::setSize),
             SELF)
        .def("set_size", py::overload_cast<float>(&Label::setSize), SELF)
        .def("set_color", &Label::setColor, SELF)
        .def("set_horizontal_alignment", &Label::setHorizontalAlignment, SELF)
        .def("set_vertical_alignment", &Label::setVerticalAlignment, SELF)
        .def_property_readonly("font", &Label::font,
                               py::return_value_policy::reference)
        .def_property_readonly("text", &Label::text)
        .def_property_readonly("horizontal_alignment",
                               &Label::horizontalAlignment)
        .def_property_readonly("vertical_alignment", &Label::verticalAlignment);

    py::class_<LabeledBox, Object>(m, "LabeledBox")
        .def(py::init<Font *>(), py::arg("font"), py::keep_alive<1, 2>())
        .def("set_position", &LabeledBox::setPosition, SELF)
        .def("set_anchor", &LabeledBox::setAnchor, SELF)
        .def("anchor_center", &LabeledBox::anchorCenter, SELF)
        .def("anchor_top_left", &LabeledBox::anchorTopLeft, SELF)
        .def("set_size", &LabeledBox::setSize, SELF)
        .def("set_padding", &LabeledBox::setPadding, SELF)
        .def("set_color", &LabeledBox::setColor, SELF)
        .def("set_texture_id", &LabeledBox::setTextureID, SELF)
        .def("set_border_thickness", &LabeledBox::setBorderThickness, SELF)
        .def("set_border_color", &LabeledBox::setBorderColor, SELF)
        .def("set_font", py::overload_cast<Font *>(&LabeledBox::setFont), SELF,
             py::keep_alive<1, 2>())
        .def("set_text", &LabeledBox::setText, SELF)
        .def("set_text_size",
             py::overload_cast<const glm::vec2 &>(&LabeledBox::setTextSize),
             SELF)
        .def("set_text_size",
             py::overload_cast<float>(&LabeledBox::setTextSize), SELF)
        .def("set_text_color", &LabeledBox::setTextColor, SELF)
        .def("set_horizontal_alignment", &LabeledBox::setHorizontalAlignment,
             SELF)
        .def("set_vertical_alignment", &LabeledBox::setVerticalAlignment, SELF)
        .def_property_readonly("padding", &LabeledBox::padding)
        .def_property_readonly("label", py::overload_cast<>(&LabeledBox::label),
                               py::return_value_policy::reference_internal)
        .def_property_readonly("background",
                               py::overload_cast<>(&LabeledBox::background),
                               py::return_value_policy::reference_internal);
}

void bindUserInput(py::module_ &m) {
    // A singleton: Python never owns or deletes it
    py::class_<UserInput, std::unique_ptr<UserInput, py::nodelete>>(m,
                                                                    "UserInput")
        .def("is_key_pressed", &UserInput::isKeyPressed, py::arg("key"))
        .def("is_key_held", &UserInput::isKeyHeld, py::arg("key"),
             py::arg("repeat_interval") = 0.033,
             py::arg("repeat_delay") = 0.150)
        .def("is_key_released", &UserInput::isKeyReleased, py::arg("key"))
        .def("bind", &UserInput::bind, py::arg("id"), py::arg("key"))
        .def("is_hotkey_pressed", &UserInput::isHotkeyPressed, py::arg("id"))
        .def("is_hotkey_held", &UserInput::isHotkeyHeld, py::arg("id"),
             py::arg("repeat_interval") = 0.033,
             py::arg("repeat_delay") = 0.150)
        .def("is_hotkey_released", &UserInput::isHotkeyReleased, py::arg("id"))
        .def("hotkey_name", &UserInput::getHotkeyName, py::arg("id"))
        .def("is_left_mouse_pressed", &UserInput::isLeftMousePressed)
        .def("is_right_mouse_pressed", &UserInput::isRightMousePressed)
        .def_property_readonly("mouse_pos", &UserInput::mousePos)
        .def("on_key", &UserInput::onKey, py::arg("key"), py::arg("action"))
        .def("on_mouse_move", &UserInput::onMouseMove, py::arg("x"),
             py::arg("y"))
        .def("on_mouse_button", &UserInput::onMouseButton, py::arg("button"),
             py::arg("action"))
        // A method, not a property: reading it marks the key as processed
        .def("last_pressed_key", &UserInput::getLastPressedKey)
        .def_static("key_name", &UserInput::getKeyName, py::arg("key"));

    m.def("user_input", &engine::userInput, py::return_value_policy::reference);
}

}  // namespace

PYBIND11_MODULE(engine, m) {
    m.doc() = "OpenGL batch renderer, text and UI objects";

    bindWindow(m);
    bindRenderer(m);
    bindFont(m);
    bindObjects(m);
    bindUserInput(m);

    m.def(
        "set_current_renderer",
        [m](py::object renderer) mutable {
            engine::setCurrentRenderer(
                renderer.is_none() ? nullptr : renderer.cast<Renderer *>());
            // Holds a reference so Python can't free the current renderer
            m.attr("_current_renderer") = renderer;
        },
        py::arg("renderer").none(true),
        "Renderer used to draw objects and load fonts. Set to None before "
        "deleting it.");
    auto color = m.def_submodule("color", "Basic colors as (r, g, b, a)");
    color.attr("BLACK") = engine::color::BLACK;
    color.attr("WHITE") = engine::color::WHITE;
    color.attr("GRAY") = engine::color::GRAY;
    color.attr("RED") = engine::color::RED;
    color.attr("GREEN") = engine::color::GREEN;
    color.attr("BLUE") = engine::color::BLUE;
    color.attr("YELLOW") = engine::color::YELLOW;
    color.attr("CYAN") = engine::color::CYAN;
    color.attr("MAGENTA") = engine::color::MAGENTA;

    m.def("relative", &engine::relative, py::arg("x"), py::arg("y"),
          "Position or size as a fraction of the window");
    m.def("time2str", &engine::time2str, py::arg("seconds"),
          "Formats a duration as MM:SS:mmm");
}

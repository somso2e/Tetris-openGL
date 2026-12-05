#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"
#include "engine/core/Object.hpp"
#include "engine/core/Rectangle.hpp"
#include "engine/core/UserInput.hpp"
#include "engine/core/Window.hpp"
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

// Setters return the object itself, so Python can chain them too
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
        // In C++ the application forwards GLFW key events to UserInput itself
        .def(
            "attach_input",
            [](Window &window, UserInput &input) {
                glfwSetWindowUserPointer(window.getHandle(), &input);
                glfwSetKeyCallback(window.getHandle(), [](GLFWwindow *handle,
                                                          int key, int,
                                                          int action, int) {
                    static_cast<UserInput *>(glfwGetWindowUserPointer(handle))
                        ->onKey(key, action);
                });
            },
            py::arg("input"), py::keep_alive<1, 2>());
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
             py::arg("position"), py::arg("size"), py::arg("texture_id"));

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

    font.def(py::init<Renderer *>(), py::arg("renderer"),
             py::keep_alive<1, 2>())
        .def("init", &Font::init, py::arg("path"), py::arg("height"))
        .def("write", &Font::write, py::arg("text"), py::arg("position"),
             py::arg("size"), py::arg("color"),
             py::arg("horizontal_alignment") = Font::HorizontalAlignment::LEFT,
             py::arg("vertical_alignment") = Font::VerticalAlignment::TOP);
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
        .def(py::init<Renderer *>(), py::arg("renderer"),
             py::keep_alive<1, 2>())
        .def(py::init<Renderer *, const glm::vec2 &, const glm::vec2 &,
                      const glm::vec4 &, GLuint>(),
             py::arg("renderer"), py::arg("position"), py::arg("size"),
             py::arg("color") = glm::vec4(1.0f), py::arg("texture_id") = 0,
             py::keep_alive<1, 2>())
        .def("set_position", &Rectangle::setPosition, SELF)
        .def("set_anchor", &Rectangle::setAnchor, SELF)
        .def("anchor_center", &Rectangle::anchorCenter, SELF)
        .def("anchor_top_left", &Rectangle::anchorTopLeft, SELF)
        .def("set_size", &Rectangle::setSize, SELF)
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
            py::arg("size"), py::arg("color") = glm::vec4(1.0f),
            py::arg("horizontal_alignment") = Font::HorizontalAlignment::CENTER,
            py::arg("vertical_alignment") = Font::VerticalAlignment::TOP,
            py::keep_alive<1, 2>())
        .def("set_font", py::overload_cast<Font *>(&Label::setFont), SELF,
             py::keep_alive<1, 2>())
        .def("set_text", &Label::setText, SELF)
        .def("set_position", &Label::setPosition, SELF)
        .def("set_size", &Label::setSize, SELF)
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
        .def("set_text_size", &LabeledBox::setTextSize, SELF)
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
    py::class_<UserInput>(m, "UserInput")
        .def(py::init<>())
        .def("is_key_pressed", &UserInput::isKeyPressed, py::arg("key"))
        .def("is_key_held", &UserInput::isKeyHeld, py::arg("key"),
             py::arg("repeat_interval") = 0.033,
             py::arg("repeat_delay") = 0.150)
        .def("is_key_released", &UserInput::isKeyReleased, py::arg("key"))
        .def("on_key", &UserInput::onKey, py::arg("key"), py::arg("action"))
        // A method, not a property: reading it marks the key as processed
        .def("last_pressed_key", &UserInput::getLastPressedKey)
        .def_static("key_name", &UserInput::getKeyName, py::arg("key"));
}

}  // namespace

PYBIND11_MODULE(engine, m) {
    m.doc() = "OpenGL batch renderer, text and UI objects";

    bindWindow(m);
    bindRenderer(m);
    bindFont(m);
    bindObjects(m);
    bindUserInput(m);

    m.def("relative", &engine::relative, py::arg("x"), py::arg("y"),
          "Position or size as a fraction of the window");
    m.def("time2str", &engine::time2str, py::arg("seconds"),
          "Formats a duration as MM:SS:mmm");
}

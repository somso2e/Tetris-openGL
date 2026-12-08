#pragma once
#include "AbstractScreen.hpp"
#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"
#include "engine/core/Rectangle.hpp"
#include "engine/graphics/Renderer.hpp"
#include "game/core/Settings.hpp"

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

class HotkeysScreen final : public AbstractScreen {
public:
    explicit HotkeysScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    void reset();
    glm::vec2 rowPosition(int index) const;
    bool isRowVisible(int index) const;

    // Textures
    GLuint arrowUpTextureID_;
    GLuint arrowDownTextureID_;

    // Menu state
    int highlightedSettingsInd_;
    int inputCustomHotkey_;
    int topModuleInd_;
    bool invalidCustomHotkey_;
    bool menuHighlighted_;

    HotkeysList displayHotkeys_;

    std::vector<engine::LabeledBox> nameBoxes_;
    std::vector<engine::LabeledBox> keyBoxes_;
    engine::LabeledBox resetBtn_;
    engine::LabeledBox applyBtn_;
    engine::LabeledBox menuBtn_;
    engine::Label invalidLabel_;
    engine::Rectangle arrowUp_;
    engine::Rectangle arrowDown_;
};

#pragma once
#include "engine/core/Label.hpp"
#include "engine/core/LabeledBox.hpp"
#include "engine/core/Rectangle.hpp"
#include "engine/graphics/Renderer.hpp"
#include "game/core/Settings.hpp"
#include "Screen.hpp"

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

class HotkeysScreen final : public Screen {
public:
    explicit HotkeysScreen(ScreenManager &screenManager);

    void update() override;
    void render() override;
    void processInput() override;

private:
    // Puts the menu back to its initial state, called when leaving the menu
    void reset();
    // Top left corner of the row of the given item (hotkeys, then RESET TO
    // DEFAULT, then APPLY) based on the current scroll
    glm::vec2 rowPosition(int index) const;
    bool isRowVisible(int index) const;

    static constexpr glm::vec2 DEFAULT_FONT_SIZE =
        glm::vec2(engine::Renderer::WINDOW_HEIGHT / 20.0f);
    static constexpr glm::vec2 FONT_SIZE = DEFAULT_FONT_SIZE * 0.9f;
    static constexpr auto MAX_VISIBLE_SETTINGS = 12;
    static constexpr glm::vec2 SETTINGS_BOX_SIZE =
        glm::vec2(engine::Renderer::WINDOW_HEIGHT / MAX_VISIBLE_SETTINGS * 7,
                  engine::Renderer::WINDOW_HEIGHT / MAX_VISIBLE_SETTINGS);
    static constexpr glm::vec2 SETTINGS_BOX_POS = glm::vec2(
        engine::Renderer::WINDOW_WIDTH / 2.0f - SETTINGS_BOX_SIZE.x, 0.0f);

    // Textures
    GLuint arrowUpTextureID_;
    GLuint arrowDownTextureID_;

    // Menu state
    int highlightedSettingsInd_;
    int inputCustomHotkey_;
    int topModuleInd_;
    bool invalidCustomHotkey_;
    bool menuHighlighted_;
    // Edited copy of the hotkeys, saved on APPLY
    HotkeysList displayHotkeys_;

    // One row per hotkey: its name on the left, its key on the right
    std::vector<engine::LabeledBox> nameBoxes_;
    std::vector<engine::LabeledBox> keyBoxes_;
    engine::LabeledBox resetBtn_;
    engine::LabeledBox applyBtn_;
    engine::LabeledBox menuBtn_;
    engine::Label invalidLabel_;
    engine::Rectangle arrowUp_;
    engine::Rectangle arrowDown_;
};

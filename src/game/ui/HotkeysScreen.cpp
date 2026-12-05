#include "HotkeysScreen.hpp"

#include "engine/utils/utils.hpp"
#include "ScreenManager.hpp"

using AppState = ScreenManager::AppState;

HotkeysScreen::HotkeysScreen(ScreenManager &screenManager)
    : Screen(screenManager)
    , arrowUpTextureID_(0)
    , arrowDownTextureID_(0)
    , highlightedSettingsInd_(0)
    , inputCustomHotkey_(GLFW_KEY_UNKNOWN)
    , topModuleInd_(0)
    , invalidCustomHotkey_(false)
    , menuHighlighted_(false)
    , resetBtn_(engine::LabeledBox(screenManager_.smallText()))
    , applyBtn_(engine::LabeledBox(screenManager_.smallText()))
    , menuBtn_(engine::LabeledBox(screenManager_.smallText()))
    , invalidLabel_(engine::Label(screenManager_.smallText()))
    , arrowUp_(engine::Rectangle(&screenManager_.renderer()))
    , arrowDown_(engine::Rectangle(&screenManager_.renderer())) {
    engine::Renderer &renderer = screenManager_.renderer();
    const auto &font = screenManager_.smallText();
    arrowUpTextureID_ = renderer.loadTexture(
        screenManager_.resourcePath("res/textures/ArrowUp.png").c_str());
    arrowDownTextureID_ = renderer.loadTexture(
        screenManager_.resourcePath("res/textures/ArrowDown.png").c_str());

    // Rows, their positions are set in render() since the list scrolls
    for (const auto &[action, key] : settings().hotkeys_) {
        nameBoxes_.emplace_back(font);
        nameBoxes_.back()
            .setText(settings().actionName(action))
            .setSize(SETTINGS_BOX_SIZE)
            .setColor(Color::GRAY2)
            .setTextSize(FONT_SIZE)
            .setPadding(2.5f);

        keyBoxes_.emplace_back(font);
        keyBoxes_.back()
            .setSize(SETTINGS_BOX_SIZE)
            .setColor(Color::GRAY1)
            .setTextSize(FONT_SIZE)
            .setPadding(2.5f);
    }

    const auto wideSize = SETTINGS_BOX_SIZE * glm::vec2(2.0f, 1.0f);
    resetBtn_.setText("RESET TO DEFAULT")
        .setSize(wideSize)
        .setColor(Color::GRAY2)
        .setTextSize(FONT_SIZE)
        .setPadding(2.5f);
    applyBtn_.setText("APPLY")
        .setSize(wideSize)
        .setColor(Color::GRAY2)
        .setTextSize(FONT_SIZE)
        .setPadding(2.5f);

    menuBtn_.setText("MENU")
        .setPosition(glm::vec2(5.0f))
        .setSize(glm::vec2(SETTINGS_BOX_SIZE.x / 3, SETTINGS_BOX_SIZE.y))
        .setColor(Color::GRAY1)
        .setTextSize(FONT_SIZE)
        .setBorderColor(Color::GRAY3)
        .setPadding(5.0f);

    invalidLabel_.setText("INVALID!")
        .setSize(FONT_SIZE)
        .setColor(Color::RED)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::LEFT)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);

    // Left of the list, around the middle of the screen
    const auto arrowsPos =
        engine::relative(0.5f, 0.5f) -
        glm::vec2(SETTINGS_BOX_SIZE.x + SETTINGS_BOX_SIZE.y * 2.0f, 0.0f);
    arrowUp_.setPosition(arrowsPos - glm::vec2(0.0f, SETTINGS_BOX_SIZE.y))
        .setSize(glm::vec2(SETTINGS_BOX_SIZE.y))
        .setColor(Color::GRAY)
        .setTextureID(arrowUpTextureID_);
    arrowDown_.setPosition(arrowsPos)
        .setSize(glm::vec2(SETTINGS_BOX_SIZE.y))
        .setColor(Color::GRAY)
        .setTextureID(arrowDownTextureID_);

    reset();
}

glm::vec2 HotkeysScreen::rowPosition(int index) const {
    return SETTINGS_BOX_POS +
           glm::vec2(0.0f, SETTINGS_BOX_SIZE.y * (index - topModuleInd_));
}

bool HotkeysScreen::isRowVisible(int index) const {
    const int row = index - topModuleInd_;
    return 0 <= row && row < MAX_VISIBLE_SETTINGS;
}

void HotkeysScreen::reset() {
    highlightedSettingsInd_ = 0;
    topModuleInd_ = 0;
    inputCustomHotkey_ = GLFW_KEY_UNKNOWN;
    invalidCustomHotkey_ = false;
    menuHighlighted_ = false;
    displayHotkeys_ = settings().hotkeys_;
}

void HotkeysScreen::update() {
    const auto highlightedAction =
        static_cast<HotkeyAction>(highlightedSettingsInd_);

    if (screenManager_.state() == AppState::EDITING_HOTKEY) {
        displayHotkeys_.at(highlightedAction) = 349;
        const int key = screenManager_.userInput().getLastPressedKey();
        if (key != GLFW_KEY_UNKNOWN) {
            inputCustomHotkey_ = key;
            screenManager_.setState(AppState::CATCHED_HOTKEY);
        }
    }

    if (screenManager_.state() == AppState::CATCHED_HOTKEY) {
        // check if the input hotkey hasnt been used before
        invalidCustomHotkey_ = false;
        if (inputCustomHotkey_ != displayHotkeys_.at(highlightedAction)) {
            for (const auto &[action, key] : displayHotkeys_) {
                if (key == inputCustomHotkey_) {
                    invalidCustomHotkey_ = true;
                    screenManager_.setState(AppState::EDITING_HOTKEY);
                    break;
                }
            }
            if (inputCustomHotkey_ > 350 || inputCustomHotkey_ < 0) {
                invalidCustomHotkey_ = true;
                screenManager_.setState(AppState::EDITING_HOTKEY);
            }
        }

        if (invalidCustomHotkey_ == false) {
            displayHotkeys_.at(highlightedAction) = inputCustomHotkey_;
            screenManager_.setState(AppState::HOTKEY_MENU);
        }
    }
}

void HotkeysScreen::render() {
    if (highlightedSettingsInd_ > topModuleInd_ + MAX_VISIBLE_SETTINGS - 1) {
        topModuleInd_++;
    } else if (highlightedSettingsInd_ < topModuleInd_ && topModuleInd_ > 0) {
        topModuleInd_--;
    }

    const int nHotkeys = displayHotkeys_.size();

    for (int i = 0; i < nHotkeys; i++) {
        if (!isRowVisible(i)) {
            continue;
        }
        nameBoxes_[i].setPosition(rowPosition(i)).draw();
        keyBoxes_[i]
            .setText(engine::UserInput::getKeyName(
                displayHotkeys_.at(static_cast<HotkeyAction>(i))))
            .setPosition(rowPosition(i) + glm::vec2(SETTINGS_BOX_SIZE.x, 0.0f))
            .draw();
    }
    // RESET TO DEFAULT and APPLY come right after the hotkeys
    if (isRowVisible(nHotkeys)) {
        resetBtn_.setPosition(rowPosition(nHotkeys)).draw();
    }
    if (isRowVisible(nHotkeys + 1)) {
        applyBtn_.setPosition(rowPosition(nHotkeys + 1)).draw();
    }

    menuBtn_.setBorderThickness(menuHighlighted_ ? 5.0f : 0.0f).draw();

    if (!menuHighlighted_) {
        glm::vec4 highlightColor = Color::GRAY3;
        float thickness = 2.5f;
        if (screenManager_.state() == AppState::EDITING_HOTKEY) {
            highlightColor = Color::WHITE;
            thickness = 3.75f;
        }

        const auto highlightedRow = rowPosition(highlightedSettingsInd_);
        if (invalidCustomHotkey_) {
            invalidLabel_
                .setPosition(highlightedRow +
                             glm::vec2(SETTINGS_BOX_SIZE.x * 2.0f + 10.0f,
                                       SETTINGS_BOX_SIZE.y / 2.0f + 10.0f))
                .draw();
            highlightColor = Color::RED;
        }

        // Spans both boxes of the row, so it can't be a border of one of them
        screenManager_.drawHighlightSelection(
            highlightedRow, SETTINGS_BOX_SIZE * glm::vec2(2.0f, 1.0f),
            thickness * 2, highlightColor);
    }

    if (topModuleInd_ != 0) {
        arrowUp_.draw();
    }
    if (topModuleInd_ != nHotkeys - MAX_VISIBLE_SETTINGS + 2) {
        arrowDown_.draw();
    }
}

void HotkeysScreen::processInput() {
    // While a new key is being caught, update() handles the keyboard
    if (screenManager_.state() != AppState::HOTKEY_MENU) {
        return;
    }
    engine::UserInput &userInput = screenManager_.userInput();
    const int nHotkeys = displayHotkeys_.size();

    // if the last input key wasn't released, don't check for any more key presses as it may cause problems

    if (!userInput.isKeyReleased(inputCustomHotkey_)) {
        return;
    }
    // reset to a unachievable index
    inputCustomHotkey_ = -1;

    if (menuHighlighted_) {
        // Back to hotkeys menu
        if (userInput.isKeyPressed(GLFW_KEY_RIGHT)) {
            menuHighlighted_ = false;
        }
        // Button selected, back to menu
        if (userInput.isKeyPressed(GLFW_KEY_ENTER)) {
            reset();
            screenManager_.setState(AppState::MAIN_MENU);
        }
    } else {
        if (userInput.isKeyPressed(
                settings().hotkey(HotkeyAction::MAIN_MENU))) {
            reset();
            screenManager_.setState(AppState::MAIN_MENU);
        }  // to "menu" button
        else if (userInput.isKeyPressed(GLFW_KEY_LEFT)) {
            menuHighlighted_ = true;
        } else if (userInput.isKeyPressed(
                       settings().hotkey(HotkeyAction::OPEN_SETTINGS))) {
            // Back to game
            reset();
            screenManager_.setState(AppState::COUNTDOWN);
        } else if (userInput.isKeyHeld(GLFW_KEY_UP)) {
            if (highlightedSettingsInd_ > 0) {
                highlightedSettingsInd_--;
            }
        } else if (userInput.isKeyHeld(GLFW_KEY_DOWN)) {
            /* There are total of "number of hotkeys"+"RESET TO
             * DEFAULT button"+"APPLY button"
             */
            if (highlightedSettingsInd_ < nHotkeys + 1) {
                highlightedSettingsInd_++;
            }
        } else if (userInput.isKeyPressed(GLFW_KEY_ENTER)) {
            // RESET TO DEFAULT was chosen
            if (highlightedSettingsInd_ == nHotkeys) {
                displayHotkeys_ = settings().defaultHotkeys_;
            }  // APPLY was chosen
            else if (highlightedSettingsInd_ == nHotkeys + 1) {
                // Save the new settings to the json file
                settings().update(displayHotkeys_);

                reset();

                if (screenManager_.previousState() == AppState::MAIN_MENU) {
                    screenManager_.setState(AppState::MAIN_MENU);
                } else {
                    screenManager_.setState(AppState::ACTIVE);
                    screenManager_.setPreviousState(AppState::ACTIVE);
                }
            } else {
                screenManager_.setState(AppState::EDITING_HOTKEY);
            }
        }
    }
}

#include "GameUI.hpp"

#include "Application.hpp"

#include <format>
#include <iomanip>
#include <sstream>

constexpr glm::vec2 GameUI::SETTINGS_BOX_SIZE =
    glm::vec2(WINDOW_HEIGHT / 12.0f * 7, WINDOW_HEIGHT / 12.0f);
constexpr glm::vec2 GameUI::SETTINGS_BOX_COORDS =
    glm::vec2(WINDOW_WIDTH / 2.0f - GameUI::SETTINGS_BOX_SIZE.x, 0.0f);
constexpr float GameUI::PAUSE_BUTTON_SIZE = WINDOW_HEIGHT / 8.0f;
constexpr glm::vec2 GameUI::PAUSE_BUTTON_COORDS =
    glm::vec2(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f) -
    glm::vec2(GameUI::PAUSE_BUTTON_SIZE / 2.0f, GameUI::PAUSE_BUTTON_SIZE);

GameUI::GameUI(Application *app, TetrisRenderer *renderer)
    : m_App(app)
    , m_Renderer(renderer) {
    displayHotkeys = Settings::hotkeys;
}

void GameUI::init() {
    highlightedSettingsInd = 0;
    topModuleInd = 0;
    inputCustomHotkey = -1;
    invalidCustomHotkey = false;
    menuHighlighted = false;
    countDownInd = 0;
    displayHotkeys = Settings::hotkeys;
}

std::string GameUI::getTime(double elapsedTime) {
    int minutes = elapsedTime / 60.0;
    int seconds = elapsedTime - minutes * 60;
    int milliseconds = (elapsedTime - minutes * 60 - seconds) * 1000;
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << minutes << ":" << std::setw(2)
       << seconds << ":" << std::setw(3) << milliseconds;
    return ss.str();
}

bool GameUI::isKeyPressed(int key) {
    if (keys[key] == GLFW_PRESS && !keysProcessed[key]) {
        keysProcessed[key] = true;
        return true;
    }
    return false;
}

bool GameUI::isKeyHeld(int key, double repeatInterval, double repeatDelay) {
    const auto timeNow = glfwGetTime();

    if (keys[key] == GLFW_PRESS && !keysProcessed[key]) {
        keysProcessed[key] = true;
        keysRepeatTimer[key] = timeNow + repeatDelay;
        return true;
    } else if (keys[key] != GLFW_RELEASE) {
        if (keysProcessed[key] &&
            timeNow >= keysRepeatTimer[key] + repeatInterval) {
            keysRepeatTimer[key] = timeNow;
            return true;
        }
    }
    return false;
}

bool GameUI::isKeyPressed(HotkeyAction action) {
    return isKeyPressed(Settings::getHotkey(action));
}

bool GameUI::isKeyHeld(HotkeyAction action, double repeatInterval,
                       double repeatDelay) {
    return isKeyHeld(Settings::getHotkey(action), repeatInterval, repeatDelay);
}

const char *GameUI::getKeyName(int key) {
    static std::array<const char *, 350> names;
    names.fill("UNKNOWN");

    names[GLFW_KEY_SPACE] = "SPACE";
    names[GLFW_KEY_APOSTROPHE] = "'";
    names[GLFW_KEY_COMMA] = ",";
    names[GLFW_KEY_MINUS] = "-";
    names[GLFW_KEY_PERIOD] = ".";
    names[GLFW_KEY_SLASH] = "/";
    names[GLFW_KEY_0] = "0";
    names[GLFW_KEY_1] = "1";
    names[GLFW_KEY_2] = "2";
    names[GLFW_KEY_3] = "3";
    names[GLFW_KEY_4] = "4";
    names[GLFW_KEY_5] = "5";
    names[GLFW_KEY_6] = "6";
    names[GLFW_KEY_7] = "7";
    names[GLFW_KEY_8] = "8";
    names[GLFW_KEY_9] = "9";
    names[GLFW_KEY_SEMICOLON] = ";";
    names[GLFW_KEY_EQUAL] = "=";
    names[GLFW_KEY_A] = "A";
    names[GLFW_KEY_B] = "B";
    names[GLFW_KEY_C] = "C";
    names[GLFW_KEY_D] = "D";
    names[GLFW_KEY_E] = "E";
    names[GLFW_KEY_F] = "F";
    names[GLFW_KEY_G] = "G";
    names[GLFW_KEY_H] = "H";
    names[GLFW_KEY_I] = "I";
    names[GLFW_KEY_J] = "J";
    names[GLFW_KEY_K] = "K";
    names[GLFW_KEY_L] = "L";
    names[GLFW_KEY_M] = "M";
    names[GLFW_KEY_N] = "N";
    names[GLFW_KEY_O] = "O";
    names[GLFW_KEY_P] = "P";
    names[GLFW_KEY_Q] = "Q";
    names[GLFW_KEY_R] = "R";
    names[GLFW_KEY_S] = "S";
    names[GLFW_KEY_T] = "T";
    names[GLFW_KEY_U] = "U";
    names[GLFW_KEY_V] = "V";
    names[GLFW_KEY_W] = "W";
    names[GLFW_KEY_X] = "X";
    names[GLFW_KEY_Y] = "Y";
    names[GLFW_KEY_Z] = "Z";
    names[GLFW_KEY_LEFT_BRACKET] = "[";
    names[GLFW_KEY_BACKSLASH] = "\\";
    names[GLFW_KEY_RIGHT_BRACKET] = "]";
    names[GLFW_KEY_GRAVE_ACCENT] = "`";
    names[GLFW_KEY_WORLD_1] = "NON-US #1";
    names[GLFW_KEY_WORLD_2] = "NON-US #2";
    names[GLFW_KEY_ESCAPE] = "ESC";
    names[GLFW_KEY_ENTER] = "ENTER";
    names[GLFW_KEY_TAB] = "TAB";
    names[GLFW_KEY_BACKSPACE] = "BACKSPACE";
    names[GLFW_KEY_INSERT] = "INSERT";
    names[GLFW_KEY_DELETE] = "DELETE";
    names[GLFW_KEY_RIGHT] = "RIGHT ARROW";
    names[GLFW_KEY_LEFT] = "LEFT ARROW";
    names[GLFW_KEY_DOWN] = "DOWN ARROW";
    names[GLFW_KEY_UP] = "UP ARROW";
    names[GLFW_KEY_PAGE_UP] = "PAGE UP";
    names[GLFW_KEY_PAGE_DOWN] = "PAGE DOWN";
    names[GLFW_KEY_HOME] = "HOME";
    names[GLFW_KEY_END] = "END";
    names[GLFW_KEY_CAPS_LOCK] = "CAPS LOCK";
    names[GLFW_KEY_SCROLL_LOCK] = "SCROLL LOCK";
    names[GLFW_KEY_NUM_LOCK] = "NUM LUCK";
    names[GLFW_KEY_PRINT_SCREEN] = "PRINT SCREEN";
    names[GLFW_KEY_PAUSE] = "PAUSE";
    names[GLFW_KEY_F1] = "F1";
    names[GLFW_KEY_F2] = "F2";
    names[GLFW_KEY_F3] = "F3";
    names[GLFW_KEY_F4] = "F4";
    names[GLFW_KEY_F5] = "F5";
    names[GLFW_KEY_F6] = "F6";
    names[GLFW_KEY_F7] = "F7";
    names[GLFW_KEY_F8] = "F8";
    names[GLFW_KEY_F9] = "F9";
    names[GLFW_KEY_F10] = "F10";
    names[GLFW_KEY_F11] = "F11";
    names[GLFW_KEY_F12] = "F12";
    names[GLFW_KEY_F13] = "F13";
    names[GLFW_KEY_F14] = "F14";
    names[GLFW_KEY_F15] = "F15";
    names[GLFW_KEY_F16] = "F16";
    names[GLFW_KEY_F17] = "F17";
    names[GLFW_KEY_F18] = "F18";
    names[GLFW_KEY_F19] = "F19";
    names[GLFW_KEY_F20] = "F20";
    names[GLFW_KEY_F21] = "F21";
    names[GLFW_KEY_F22] = "F22";
    names[GLFW_KEY_F23] = "F23";
    names[GLFW_KEY_F24] = "F24";
    names[GLFW_KEY_F25] = "F25";
    names[GLFW_KEY_KP_0] = "KEYPAD 0";
    names[GLFW_KEY_KP_1] = "KEYPAD 1";
    names[GLFW_KEY_KP_2] = "KEYPAD 2";
    names[GLFW_KEY_KP_3] = "KEYPAD 3";
    names[GLFW_KEY_KP_4] = "KEYPAD 4";
    names[GLFW_KEY_KP_5] = "KEYPAD 5";
    names[GLFW_KEY_KP_6] = "KEYPAD 6";
    names[GLFW_KEY_KP_7] = "KEYPAD 7";
    names[GLFW_KEY_KP_8] = "KEYPAD 8";
    names[GLFW_KEY_KP_9] = "KEYPAD 9";
    names[GLFW_KEY_KP_DECIMAL] = "KEYPAD DECIMAL";
    names[GLFW_KEY_KP_DIVIDE] = "KEYPAD /";
    names[GLFW_KEY_KP_MULTIPLY] = "KEYPAD *";
    names[GLFW_KEY_KP_SUBTRACT] = "KEYPAD -";
    names[GLFW_KEY_KP_ADD] = "KEYPAD +";
    names[GLFW_KEY_KP_ENTER] = "KEYPAD ENTER";
    names[GLFW_KEY_KP_EQUAL] = "KEYPAD =";
    names[GLFW_KEY_LEFT_SHIFT] = "LEFT SHIFT";
    names[GLFW_KEY_LEFT_CONTROL] = "LEFT CTRL";
    names[GLFW_KEY_LEFT_ALT] = "LEFT ALT";
    names[GLFW_KEY_LEFT_SUPER] = "LEFT SUPER";
    names[GLFW_KEY_RIGHT_SHIFT] = "RIGHT SHIFT";
    names[GLFW_KEY_RIGHT_CONTROL] = "RIGHT CONTROL";
    names[GLFW_KEY_RIGHT_ALT] = "RIGHT ALT";
    names[GLFW_KEY_RIGHT_SUPER] = "RIGHT SUPER";
    names[GLFW_KEY_MENU] = "MENU";
    names[349] = "PRESS NEW KEY";
    if (0 < key && key < 350) {
        return names[key];
    } else {
        return "UNKOWN";
    }
}

void GameUI::processInput() {
    const auto arr = Settings::json.at("settings").at("Auto Repeat time");
    const auto das = Settings::json.at("settings").at("Delayed Auto Shift");
    const auto sds = Settings::json.at("settings").at("Soft Drop Speed");

    switch (m_App->state) {
        case AppState::MAIN_MENU: {
            if (isKeyPressed(GLFW_KEY_UP)) {
                if (highlightedSettingsInd > 0) {
                    highlightedSettingsInd--;
                }
            } else if (isKeyPressed(GLFW_KEY_DOWN)) {
                // total of 3 buttons on the main menu
                if (highlightedSettingsInd < 3) {
                    highlightedSettingsInd++;
                }
            } else if (isKeyPressed(GLFW_KEY_ENTER)) {
                switch (highlightedSettingsInd) {
                    case 0:
                        // PLAY button
                        m_App->state = AppState::GAME_MODE_MENU;
                        break;
                    case 1:
                        // SETTINGS button
                        highlightedSettingsInd = 0;
                        m_App->previousState = AppState::MAIN_MENU;
                        m_App->state = AppState::HOTKEY_MENU;
                        break;
                    case 2:
                        // TOP RECORDS button
                        m_App->state = AppState::HIGH_SCORE_MENU;
                        break;
                    case 3:
                        // ABOUT button
                        m_App->state = AppState::ABOUT;
                        break;
                }
                highlightedSettingsInd = 0;
            }
            break;
        }
        case AppState::HIGH_SCORE_MENU: {
            if (isKeyPressed(GLFW_KEY_ENTER)) {
                m_App->state = AppState::MAIN_MENU;
            }
            break;
        }
        case AppState::GAME_MODE_MENU: {
            if (isKeyPressed(GLFW_KEY_UP)) {
                if (highlightedSettingsInd > 0) {
                    highlightedSettingsInd--;
                }
            } else if (isKeyPressed(GLFW_KEY_DOWN)) {
                // total of 3 buttons on the game mode menu
                if (highlightedSettingsInd < 2) {
                    highlightedSettingsInd++;
                }
            } else if (isKeyPressed(GLFW_KEY_ENTER)) {
                if (highlightedSettingsInd == 0) {
                    m_App->logic.setGameMode(core::GameMode::CLASSIC);
                    m_App->state = AppState::COUNT_DOWN;
                    countDownTimer = 0.0;
                    countDownInd = 0;
                } else if (highlightedSettingsInd == 1) {
                    m_App->logic.setGameMode(core::GameMode::FOURTY_LINES);
                    m_App->state = AppState::COUNT_DOWN;
                    countDownTimer = 0.0;
                    countDownInd = 0;
                } else if (highlightedSettingsInd == 2) {
                    m_App->state = AppState::MAIN_MENU;
                }
                highlightedSettingsInd = 0;
            }
            break;
        }
        case AppState::ACTIVE: {
            if (isKeyHeld(HotkeyAction::SOFT_DROP, sds, 0.0)) {
                m_App->logic.processInput(core::Movement::DOWN);
            }
            if (isKeyHeld(HotkeyAction::MOVE_RIGHT, arr, das)) {
                m_App->logic.processInput(core::Movement::RIGHT);
            }
            if (isKeyHeld(HotkeyAction::MOVE_LEFT, arr, das)) {
                m_App->logic.processInput(core::Movement::LEFT);
            }

            if (isKeyPressed(HotkeyAction::ROTATE_R)) {
                m_App->logic.processInput(core::Movement::ROTATE_R);
            }
            if (isKeyPressed(HotkeyAction::ROTATE_L)) {
                m_App->logic.processInput(core::Movement::ROTATE_L);
            }
            if (isKeyPressed(HotkeyAction::ROTATE_180)) {
                m_App->logic.processInput(core::Movement::ROTATE2);
            }

            if (isKeyPressed(HotkeyAction::HARD_DROP)) {
                m_App->logic.processInput(core::Movement::HARD_DROP);
            }

            if (isKeyPressed(HotkeyAction::SWAP)) {
                m_App->logic.processInput(core::Movement::SWAP);
            }

            if (isKeyPressed(HotkeyAction::RESTART)) {
                m_App->logic.start();
            }

            if (isKeyPressed(HotkeyAction::PAUSE)) {
                m_App->state = AppState::PAUSE;
            }

            if (isKeyPressed(HotkeyAction::MAIN_MENU)) {
                m_App->logic.start();
                m_App->state = AppState::MAIN_MENU;
                highlightedSettingsInd = 0;
            }

            if (isKeyPressed(HotkeyAction::OPEN_SETTINGS)) {
                m_App->state = AppState::HOTKEY_MENU;
            }
            break;
        }
        case AppState::PAUSE: {
            if (isKeyPressed(HotkeyAction::PAUSE)) {
                m_App->state = AppState::COUNT_DOWN;
                countDownTimer = 0.0;
                countDownInd = 0;
            } else if (isKeyPressed(HotkeyAction::OPEN_SETTINGS)) {
                m_App->state = AppState::HOTKEY_MENU;
            } else if (isKeyPressed(HotkeyAction::MAIN_MENU)) {
                m_App->logic.start();
                m_App->state = AppState::MAIN_MENU;
                highlightedSettingsInd = 0;
            }
            break;
        }
        case AppState::GAME_OVER:
        case AppState::YOU_WON:
            if (isKeyPressed(HotkeyAction::RESTART)) {
                m_App->logic.start();
                m_App->state = AppState::COUNT_DOWN;
                countDownTimer = 0.0;
                countDownInd = 0;
            } else if (isKeyPressed(HotkeyAction::OPEN_SETTINGS)) {
                m_App->state = AppState::HOTKEY_MENU;
            } else if (isKeyPressed(HotkeyAction::MAIN_MENU)) {
                m_App->logic.start();
                m_App->state = AppState::MAIN_MENU;
                highlightedSettingsInd = 0;
            }
            break;
        case AppState::HOTKEY_MENU:
            /*	if the last input key wasn't released, don't check for any more key presses
			as it may cause problems
		*/
            if (keys[inputCustomHotkey] == GLFW_RELEASE) {
                //reset to a unachievable index
                inputCustomHotkey = -1;

                if (menuHighlighted) {
                    //Back to hotkeys menu
                    if (isKeyPressed(GLFW_KEY_RIGHT)) {
                        menuHighlighted = false;
                    }
                    //Button selected, back to menu
                    if (isKeyPressed(GLFW_KEY_ENTER)) {
                        highlightedSettingsInd = 0;
                        topModuleInd = 0;
                        menuHighlighted = false;
                        if (m_App->previousState == AppState::MAIN_MENU) {
                            m_App->state = AppState::MAIN_MENU;
                        } else {
                            m_App->state = AppState::COUNT_DOWN;
                            countDownTimer = 0.0;
                            countDownInd = 0;
                        }
                    }
                } else {
                    if (isKeyPressed(HotkeyAction::MAIN_MENU)) {
                        m_App->state = AppState::MAIN_MENU;
                        highlightedSettingsInd = 0;
                    }  //to "menu" button
                    else if (isKeyPressed(GLFW_KEY_LEFT)) {
                        menuHighlighted = true;
                    } else if (isKeyPressed(HotkeyAction::OPEN_SETTINGS)) {
                        //Back to game
                        highlightedSettingsInd = 0;
                        topModuleInd = 0;
                        displayHotkeys = Settings::hotkeys;
                        m_App->state = AppState::COUNT_DOWN;
                        countDownTimer = 0.0;
                        countDownInd = 0;
                    } else if (isKeyHeld(GLFW_KEY_UP)) {
                        if (highlightedSettingsInd > 0) {
                            highlightedSettingsInd--;
                        }
                    } else if (isKeyHeld(GLFW_KEY_DOWN)) {
                        // There are total of "number of hotkeys"+"RESET TO DEFAULT button"+"APPLY button"
                        if (highlightedSettingsInd <
                            (int)Settings::hotkeys.size() + 1) {
                            highlightedSettingsInd++;
                        }
                    } else if (isKeyPressed(GLFW_KEY_ENTER)) {
                        //RESET TO DEFAULT was chosen
                        if ((unsigned int)highlightedSettingsInd ==
                            Settings::hotkeys.size()) {
                            displayHotkeys = Settings::defaultHotkeys;
                            m_App->state = AppState::HOTKEY_MENU;
                        }  // APPLY was chosen
                        else if ((unsigned int)highlightedSettingsInd ==
                                 Settings::hotkeys.size() + 1) {
                            // Save the new settings to the json file
                            Settings::update(displayHotkeys);

                            highlightedSettingsInd = 0;
                            topModuleInd = 0;

                            if (m_App->previousState == AppState::MAIN_MENU) {
                                m_App->state = AppState::MAIN_MENU;
                            } else {
                                m_App->state = AppState::COUNT_DOWN;
                                countDownTimer = 0.0;
                                countDownInd = 0;
                            }
                        } else {
                            m_App->state = AppState::EDITING_HOTKEY;
                        }
                    }
                }
            }
            break;
        case AppState::ABOUT:
            if (isKeyPressed(GLFW_KEY_ENTER)) {
                m_App->state = AppState::MAIN_MENU;
            }
            break;
        case AppState::EDITING_HOTKEY: {
            auto it = displayHotkeys.begin();
            std::advance(it, highlightedSettingsInd);
            it->second = 349;
            for (int i = 0; i < 350; i++) {
                if (keys[i] && !keysProcessed[i]) {
                    inputCustomHotkey = i;
                    keysProcessed[i] = true;
                    m_App->state = AppState::CATCHED_HOTKEY;
                    break;
                }
            }
            break;
        }
        case AppState::CATCHED_HOTKEY: {
            invalidCustomHotkey = false;
            auto it = displayHotkeys.begin();
            std::advance(it, highlightedSettingsInd);
            if (inputCustomHotkey != it->second) {
                for (const auto &[action, key] : displayHotkeys) {
                    if (key == inputCustomHotkey) {
                        invalidCustomHotkey = true;
                        m_App->state = AppState::EDITING_HOTKEY;
                        break;
                    }
                }
                if (inputCustomHotkey >= 350 || inputCustomHotkey < 0) {
                    invalidCustomHotkey = true;
                    m_App->state = AppState::EDITING_HOTKEY;
                }
            }

            if (!invalidCustomHotkey) {
                it->second = inputCustomHotkey;
                m_App->state = AppState::HOTKEY_MENU;
            }
            break;
        }
        default:
            break;
    }
}

void GameUI::update() {
    if (m_App->state == AppState::COUNT_DOWN) {
        double timeNow = glfwGetTime();
        if (timeNow - countDownTimer >= 1.0) {
            if (countDownInd == 2) {
                m_App->state = AppState::ACTIVE;
                countDownInd = 0;
            } else {
                countDownInd++;
            }
            countDownTimer = timeNow;
        }
    }
}

void GameUI::renderPause() {
    m_Renderer->m_Renderer->drawQuad(
        PAUSE_BUTTON_COORDS, glm::vec2(PAUSE_BUTTON_SIZE), core::Color::WHITE);

    m_Renderer->m_SmallText->write(
        std::string("PRESS ") +
            getKeyName(Settings::getHotkey(HotkeyAction::PAUSE)) + " TO RESUME",
        glm::vec2(WINDOW_WIDTH / 2,
                  WINDOW_HEIGHT / 2 + PAUSE_BUTTON_SIZE * 0.4f),
        glm::vec2(PAUSE_BUTTON_SIZE / 2.5f), core::Color::WHITE,
        Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
}

void GameUI::renderGameOver() {
    m_Renderer->m_BigText->write(
        "GAME OVER",
        glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2) -
            glm::vec2(0.0f, PAUSE_BUTTON_SIZE * 0.5f),
        glm::vec2(PAUSE_BUTTON_SIZE * 1.5f), core::Color::WHITE,
        Text::HorizontalAlignment::CENTER);
    m_Renderer->m_SmallText->write(
        std::string("PRESS ") +
            getKeyName(Settings::getHotkey(HotkeyAction::RESTART)) +
            " TO RESTART",
        glm::vec2(WINDOW_WIDTH / 2,
                  WINDOW_HEIGHT / 2 + PAUSE_BUTTON_SIZE * 0.2f),
        glm::vec2(PAUSE_BUTTON_SIZE / 2.5f), core::Color::WHITE,
        Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
}

void GameUI::renderYouWon() {
    m_Renderer->m_BigText->write(
        "YOU WON",
        glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2) -
            glm::vec2(0.0f, PAUSE_BUTTON_SIZE * 0.5f),
        glm::vec2(PAUSE_BUTTON_SIZE * 1.5f), core::Color::WHITE,
        Text::HorizontalAlignment::CENTER);
    auto text = std::format(
        "{} \n PRESS {} TO RESTART", getTime(m_App->logic.getElapsedTime()),
        getKeyName(Settings::getHotkey(HotkeyAction::RESTART)));
    m_Renderer->m_SmallText->write(
        text,
        glm::vec2(WINDOW_WIDTH / 2,
                  WINDOW_HEIGHT / 2 + PAUSE_BUTTON_SIZE * 0.2f),
        glm::vec2(PAUSE_BUTTON_SIZE / 2.5f), core::Color::WHITE,
        Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
}

void GameUI::renderCountDown() {
    static const char *numbers[] = {"3", "2", "1"};
    static float size = (float)WINDOW_HEIGHT / 4;
    m_Renderer->m_BigText->write(
        numbers[countDownInd], glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2),
        glm::vec2(size), core::Color::WHITE, Text::HorizontalAlignment::CENTER,
        Text::VerticalAlignment::CENTER);
}

void GameUI::renderHotkeysMenu() {
    if (highlightedSettingsInd > topModuleInd + MAX_VISIBLE_SETTINGS - 1) {
        topModuleInd++;
    } else if (highlightedSettingsInd < topModuleInd && topModuleInd > 0) {
        topModuleInd--;
    }

    auto position = SETTINGS_BOX_COORDS;
    static const float offset = 2.5f;
    static const glm::vec2 fontSize = DEFAULT_FONT_SIZE * 0.9f;

    auto max = std::min((int)Settings::hotkeys.size(),
                        topModuleInd + MAX_VISIBLE_SETTINGS + 1);

    for (auto i = topModuleInd; i < max; i++) {
        auto it = displayHotkeys.begin();
        std::advance(it, i);
        auto action = it->first;
        auto &key = it->second;
        const char *name = Settings::getActionName(action);

        m_Renderer->m_Renderer->drawQuad(
            position + glm::vec2(offset),
            SETTINGS_BOX_SIZE - glm::vec2(offset) * 2.0f, core::Color::GRAY2);
        m_Renderer->m_SmallText->write(
            name, position + SETTINGS_BOX_SIZE / 2.0f, fontSize,
            core::Color::WHITE, Text::HorizontalAlignment::CENTER,
            Text::VerticalAlignment::CENTER);

        m_Renderer->m_Renderer->drawQuad(
            position + glm::vec2(SETTINGS_BOX_SIZE.x, 0.0f) + glm::vec2(offset),
            SETTINGS_BOX_SIZE - glm::vec2(offset) * 2.0f, core::Color::GRAY1);
        m_Renderer->m_SmallText->write(
            getKeyName(key),
            position + glm::vec2(SETTINGS_BOX_SIZE.x, 0.0f) +
                SETTINGS_BOX_SIZE / 2.0f,
            fontSize, core::Color::WHITE, Text::HorizontalAlignment::CENTER,
            Text::VerticalAlignment::CENTER);

        position.y += SETTINGS_BOX_SIZE.y;
    }
    if (topModuleInd >= (int)Settings::hotkeys.size() - MAX_VISIBLE_SETTINGS) {
        m_Renderer->m_Renderer->drawQuad(
            position + glm::vec2(offset),
            glm::vec2(2 * SETTINGS_BOX_SIZE.x, SETTINGS_BOX_SIZE.y) -
                glm::vec2(offset) * 2.0f,
            core::Color::GRAY2);
        m_Renderer->m_SmallText->write(
            "RESET TO DEFAULT",
            position + glm::vec2(SETTINGS_BOX_SIZE.x / 2.0f, 0.0f) +
                SETTINGS_BOX_SIZE / 2.0f,
            fontSize, core::Color::WHITE, Text::HorizontalAlignment::CENTER,
            Text::VerticalAlignment::CENTER);
    }
    position.y += SETTINGS_BOX_SIZE.y;
    if (topModuleInd ==
        (int)(Settings::hotkeys.size() - MAX_VISIBLE_SETTINGS + 2)) {
        m_Renderer->m_Renderer->drawQuad(
            position + glm::vec2(offset),
            glm::vec2(2 * SETTINGS_BOX_SIZE.x, SETTINGS_BOX_SIZE.y) -
                glm::vec2(offset) * 2.0f,
            core::Color::GRAY2);
        m_Renderer->m_SmallText->write(
            "APPLY",
            position + glm::vec2(SETTINGS_BOX_SIZE.x / 2.0f, 0.0f) +
                SETTINGS_BOX_SIZE / 2.0f,
            fontSize, core::Color::WHITE, Text::HorizontalAlignment::CENTER,
            Text::VerticalAlignment::CENTER);
    }
    m_Renderer->m_Renderer->drawQuad(
        glm::vec2(offset) * 4.0f,
        glm::vec2(SETTINGS_BOX_SIZE.x / 3, SETTINGS_BOX_SIZE.y),
        core::Color::GRAY1);
    m_Renderer->m_SmallText->write(
        "MENU",
        glm::vec2(SETTINGS_BOX_SIZE.x / 3, SETTINGS_BOX_SIZE.y) / 2.0f +
            glm::vec2(offset) * 4.0f,
        fontSize, core::Color::WHITE, Text::HorizontalAlignment::CENTER,
        Text::VerticalAlignment::CENTER);

    glm::vec4 highlightColor = core::Color::GRAY3;
    if (menuHighlighted) {
        drawHighlightSelection(
            glm::vec2(offset) * 3.0f,
            glm::vec2(SETTINGS_BOX_SIZE.x / 3, SETTINGS_BOX_SIZE.y), offset * 2,
            highlightColor);

    } else {
        float thickness = offset;
        if (m_App->state == AppState::EDITING_HOTKEY) {
            highlightColor = core::Color::WHITE;
            thickness = offset * 1.5f;
        }

        if (invalidCustomHotkey) {
            m_Renderer->m_SmallText->write(
                "INVALID!",
                SETTINGS_BOX_COORDS +
                    glm::vec2(SETTINGS_BOX_SIZE.x * 2.0f,
                              SETTINGS_BOX_SIZE.y * (highlightedSettingsInd -
                                                     topModuleInd + 0.5f)) +
                    glm::vec2(offset) * 4.0f,
                fontSize, core::Color::RED, Text::HorizontalAlignment::LEFT,
                Text::VerticalAlignment::CENTER);
            highlightColor = core::Color::RED;
        }

        drawHighlightSelection(
            SETTINGS_BOX_COORDS +
                glm::vec2(0.0f, SETTINGS_BOX_SIZE.y *
                                    (highlightedSettingsInd - topModuleInd)),
            glm::vec2(2 * SETTINGS_BOX_SIZE.x, SETTINGS_BOX_SIZE.y),
            thickness * 2, highlightColor);
    }

    if (topModuleInd != 0) {
        m_Renderer->m_Renderer->drawQuad(
            glm::vec2(WINDOW_WIDTH / 2 - SETTINGS_BOX_SIZE.x -
                          SETTINGS_BOX_SIZE.y * 2.0f,
                      WINDOW_HEIGHT / 2 - SETTINGS_BOX_SIZE.y),
            glm::vec2(SETTINGS_BOX_SIZE.y), core::Color::GRAY);
    }
    if (topModuleInd !=
        (int)(Settings::hotkeys.size() - MAX_VISIBLE_SETTINGS + 2)) {
        m_Renderer->m_Renderer->drawQuad(
            glm::vec2(WINDOW_WIDTH / 2 - SETTINGS_BOX_SIZE.x -
                          SETTINGS_BOX_SIZE.y * 2.0f,
                      WINDOW_HEIGHT / 2),
            glm::vec2(SETTINGS_BOX_SIZE.y), core::Color::GRAY);
    }
}

void GameUI::renderScore() {
    m_Renderer->m_Renderer->drawQuad(TetrisRenderer::SCORE_WINDOW_COORDS,
                                     glm::vec2(4 * TetrisRenderer::CELL_SIZE),
                                     core::Color::WHITE,
                                     m_Renderer->m_GridTextureId);
    if (m_App->logic.getGameMode() == core::GameMode::CLASSIC) {
        auto text =
            std::format("SCORE:\n {}\nLEVEL:\n{}", m_App->logic.getScore(),
                        m_App->logic.getLevel());
        m_Renderer->m_SmallText->write(
            text,
            TetrisRenderer::SCORE_WINDOW_COORDS +
                glm::vec2(TetrisRenderer::CELL_SIZE * 2),
            DEFAULT_FONT_SIZE * 0.9f, core::Color::WHITE,
            Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
    } else {
        auto text = std::format("Lines \n {}/40\nTime:",
                                m_App->logic.getTotalLinesCleared());
        m_Renderer->m_SmallText->write(
            text,
            TetrisRenderer::SCORE_WINDOW_COORDS +
                TetrisRenderer::CELL_SIZE * glm::vec2(2.0f, 1.5f),
            DEFAULT_FONT_SIZE * 0.9f, core::Color::WHITE,
            Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
        m_Renderer->m_SmallText->write(
            getTime(m_App->logic.getElapsedTime()),
            TetrisRenderer::SCORE_WINDOW_COORDS +
                TetrisRenderer::CELL_SIZE * 2 +
                glm::vec2(0, DEFAULT_FONT_SIZE.x * 0.9 * 1.5),
            DEFAULT_FONT_SIZE * 0.7f, core::Color::WHITE,
            Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
    }
}
void GameUI::drawHighlightSelection(const glm::vec2 &position,
                                    const glm::vec2 &size,
                                    const float &thickness,
                                    const glm::vec4 &color) {
    //Upper line
    m_Renderer->m_Renderer->drawQuad(position, glm::vec2(size.x, thickness),
                                     color);
    // Lower line
    m_Renderer->m_Renderer->drawQuad(
        position + glm::vec2(0.0f, size.y - thickness),
        glm::vec2(size.x, thickness), color);
    // Left line
    m_Renderer->m_Renderer->drawQuad(position, glm::vec2(thickness, size.y),
                                     color);
    // Right line
    m_Renderer->m_Renderer->drawQuad(
        position + glm::vec2(size.x - thickness, 0.0f),
        glm::vec2(thickness, size.y), color);
}

void GameUI::renderGameModeSelect() {
    static const float offset = 5.0f;
    const std::vector<const char *> buttons = {"CLASSIC", "40 LINES", "BACK"};

    static const auto size = glm::vec2(WINDOW_WIDTH / 3, WINDOW_HEIGHT / 9);
    auto pos = glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2) -
               (buttons.size() / 2.0f) * glm::vec2(0.0f, size.y) -
               glm::vec2(offset);

    drawHighlightSelection(
        pos - size / 2.0f +
            glm::vec2(0.0f, size.y * (highlightedSettingsInd + 0.5f)),
        size, offset, core::Color::GRAY3);

    for (const auto &button : buttons) {
        m_Renderer->m_Renderer->drawQuad(
            pos - glm::vec2(size.x, 0.0f) / 2.0f + glm::vec2(offset),
            size - glm::vec2(offset) * 2.0f, core::Color::GRAY2);
        m_Renderer->m_SmallText->write(
            button, pos + glm::vec2(0.0f, size.y) / 2.0f, glm::vec2(size.y / 2),
            core::Color::WHITE, Text::HorizontalAlignment::CENTER,
            Text::VerticalAlignment::CENTER);
        pos.y += size.y;
    }
}

void GameUI::renderMainMenu() {
    m_Renderer->m_BigText->write(
        "TETRIS", glm::vec2(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 4.0f),
        glm::vec2(WINDOW_HEIGHT / 4.0f), core::Color::WHITE,
        Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
    static const float offset = 5.0f;

    static const auto size = glm::vec2(WINDOW_WIDTH / 3, WINDOW_HEIGHT / 9);
    auto pos = glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2);

    drawHighlightSelection(
        pos - size / 2.0f + glm::vec2(0.0f, size.y * highlightedSettingsInd),
        size, offset, core::Color::GRAY3);

    const char *buttons[] = {"PLAY", "SETTINGS", "HIGH SCORES", "ABOUT"};
    for (const auto &button : buttons) {
        m_Renderer->m_Renderer->drawQuad(pos - size / 2.0f + glm::vec2(offset),
                                         size - glm::vec2(offset) * 2.0f,
                                         core::Color::GRAY2);
        m_Renderer->m_SmallText->write(
            button, pos, glm::vec2(size.y / 2), core::Color::WHITE,
            Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
        pos.y += size.y;
    }
}

void GameUI::renderAbout() {
    m_Renderer->m_SmallText->write(
        "Tetris  clone  made  using  OpenGL  in  C++\n"
        "Developed  by  Somso2e  in  the  spring  of  2022  as  a "
        " passion  project.\n"
        "The  full  source  code  is  available  at\n"
        "https://github.com/somso2e/Tetris-openGL",
        glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 4),
        glm::vec2(DEFAULT_FONT_SIZE / 1.2f), core::Color::WHITE,
        Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::TOP);

    static const auto pos = glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT * 3 / 4);
    static const auto size = glm::vec2(WINDOW_WIDTH / 3, WINDOW_HEIGHT / 9);
    static const float offset = 5.0f;

    m_Renderer->m_Renderer->drawQuad(
        glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT * 3 / 4) - size / 2.0f +
            glm::vec2(offset),
        size - glm::vec2(offset) * 2.0f, core::Color::GRAY1);
    drawHighlightSelection(pos - size / 2.0f, size, offset, core::Color::GRAY3);

    m_Renderer->m_SmallText->write(
        "BACK", glm::vec2(WINDOW_WIDTH / 2, WINDOW_HEIGHT * 3 / 4),
        DEFAULT_FONT_SIZE, core::Color::WHITE,
        Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
}

void GameUI::renderRecordsMenu() {
    auto &recordsList = Settings::json.at("high scores");

    static const glm::vec2 offset = glm::vec2(2.5f);
    static const auto size = glm::vec2(SETTINGS_BOX_SIZE.x, WINDOW_HEIGHT / 12);
    auto position = glm::vec2(WINDOW_WIDTH / 2 - size.x, 0.0f);
    static const char *gameModes[] = {"CLASSIC", "40 LINES"};
    auto pos = position;
    for (int g = 0; g < 2; g++) {
        m_Renderer->m_Renderer->drawQuad(pos + offset, size - offset * 2.0f,
                                         core::Color::GRAY3);
        m_Renderer->m_SmallText->write(gameModes[g], pos + size / 2.0f,
                                       DEFAULT_FONT_SIZE, core::Color::WHITE,
                                       Text::HorizontalAlignment::CENTER,
                                       Text::VerticalAlignment::CENTER);
        pos.y += size.y;
        std::array<std::string, 10> scores;
        if (g == 0) {
            auto recordList = recordsList.at("classic").get<std::vector<int>>();
            scores.fill("-");
            for (int s = 0; s < std::min((int)recordList.size(), 10); s++) {
                scores.at(s) = std::to_string(recordList.at(s));
            }

        } else {
            auto recordList =
                recordsList.at("fourty lines").get<std::vector<double>>();
            scores.fill("--:--:---");
            for (int s = 0; s < std::min((int)recordList.size(), 10); s++) {
                scores.at(s) = getTime(recordList.at(s));
            }
        }
        for (int i = 0; i < 10; i++) {
            m_Renderer->m_Renderer->drawQuad(pos + offset, size - offset * 2.0f,
                                             core::Color::GRAY1);
            m_Renderer->m_SmallText->write(
                scores[i], pos + 2.0f * offset + size / 2.0f, DEFAULT_FONT_SIZE,
                core::Color::WHITE, Text::HorizontalAlignment::CENTER,
                Text::VerticalAlignment::CENTER);
            pos.y += size.y;
        }
        pos.x += size.x;
        pos.y = position.y;
    }
    auto p = position + glm::vec2(0, 11 * size.y) + offset;
    auto s = size * glm::vec2(2.0f, 1.0f) - offset * 2.0f;
    m_Renderer->m_Renderer->drawQuad(p, s, core::Color::GRAY2);
    drawHighlightSelection(position + glm::vec2(0, 11 * size.y),
                           size * glm::vec2(2.0f, 1.0f), offset.x,
                           core::Color::GRAY3);
    m_Renderer->m_SmallText->write(
        "BACK", p + s / 2.0f, DEFAULT_FONT_SIZE, core::Color::WHITE,
        Text::HorizontalAlignment::CENTER, Text::VerticalAlignment::CENTER);
}

void GameUI::render() {
    if (m_App->state == AppState::ACTIVE || m_App->state == AppState::PAUSE ||
        m_App->state == AppState::GAME_OVER ||
        m_App->state == AppState::COUNT_DOWN ||
        m_App->state == AppState::YOU_WON) {
        m_Renderer->render(m_App->logic);
        renderScore();
    }

    if (m_App->state != AppState::ACTIVE) {
        if (m_App->state == AppState::HOTKEY_MENU ||
            m_App->state == AppState::EDITING_HOTKEY) {
            renderHotkeysMenu();
        } else if (m_App->state == AppState::MAIN_MENU) {
            renderMainMenu();
        } else if (m_App->state == AppState::ABOUT) {
            renderAbout();
        } else if (m_App->state == AppState::GAME_MODE_MENU) {
            renderGameModeSelect();
        } else if (m_App->state == AppState::HIGH_SCORE_MENU) {
            renderRecordsMenu();
        } else {
            // Draw the background for menus
            m_Renderer->m_Renderer->drawQuad(
                /*position=*/glm::vec2(0.0f),
                /*size=*/
                glm::vec2(WINDOW_WIDTH, WINDOW_HEIGHT),
                /*color=*/glm::vec4(0.0f, 0.0f, 0.0f, 0.5f));

            if (m_App->state == AppState::PAUSE) {
                renderPause();
            } else if (m_App->state == AppState::GAME_OVER) {
                renderGameOver();
            } else if (m_App->state == AppState::COUNT_DOWN) {
                renderCountDown();
            } else if (m_App->state == AppState::YOU_WON) {
                renderYouWon();
            }
        }
    }
}

void GameUI::recordData() {
    if (!Settings::json["settings"]["record data"])
        return;

    if (m_App->logic.getGameMode() == core::GameMode::CLASSIC) {
        auto &scores = Settings::json["high scores"]["classic"];
        scores.push_back(m_App->logic.getScore());
        std::sort(scores.begin(), scores.end(), std::greater<int>());
        if (scores.size() > 10)
            scores.erase(scores.begin() + 10, scores.end());
    } else {
        auto &times = Settings::json["high scores"]["fourty lines"];
        times.push_back(m_App->logic.getElapsedTime());
        std::sort(times.begin(), times.end());
        if (times.size() > 10)
            times.erase(times.begin() + 10, times.end());
    }
    Settings::save();
}

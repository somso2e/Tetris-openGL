#include "Settings.hpp"

#include <GLFW/glfw3.h>

#include <filesystem>
#include <fstream>

nlohmann::ordered_json Settings::json;
nlohmann::ordered_json Settings::defaultJson;
Hotkeys_t Settings::hotkeys;
Hotkeys_t Settings::defaultHotkeys;

const char *Settings::getActionName(HotkeyAction action) {
    switch (action) {
        case HotkeyAction::MOVE_RIGHT:
            return "MOVE RIGHT";
        case HotkeyAction::MOVE_LEFT:
            return "MOVE LEFT";
        case HotkeyAction::SOFT_DROP:
            return "SOFT DROP";
        case HotkeyAction::HARD_DROP:
            return "HARD DROP";
        case HotkeyAction::ROTATE_R:
            return "ROTATE R";
        case HotkeyAction::ROTATE_L:
            return "ROTATE L";
        case HotkeyAction::ROTATE_180:
            return "ROTATE 180";
        case HotkeyAction::SWAP:
            return "SWAP";
        case HotkeyAction::PAUSE:
            return "PAUSE";
        case HotkeyAction::RESTART:
            return "RESTART";
        case HotkeyAction::OPEN_SETTINGS:
            return "OPEN SETTINGS";
        case HotkeyAction::MAIN_MENU:
            return "MAIN MENU";
        default:
            return "UNKNOWN";
    }
}

void Settings::init() {
    defaultHotkeys = {{HotkeyAction::MOVE_RIGHT, GLFW_KEY_RIGHT},
                      {HotkeyAction::MOVE_LEFT, GLFW_KEY_LEFT},
                      {HotkeyAction::SOFT_DROP, GLFW_KEY_DOWN},
                      {HotkeyAction::HARD_DROP, GLFW_KEY_SPACE},
                      {HotkeyAction::ROTATE_R, GLFW_KEY_UP},
                      {HotkeyAction::ROTATE_L, GLFW_KEY_Z},
                      {HotkeyAction::ROTATE_180, GLFW_KEY_A},
                      {HotkeyAction::SWAP, GLFW_KEY_C},
                      {HotkeyAction::PAUSE, GLFW_KEY_P},
                      {HotkeyAction::RESTART, GLFW_KEY_R},
                      {HotkeyAction::OPEN_SETTINGS, GLFW_KEY_GRAVE_ACCENT},
                      {HotkeyAction::MAIN_MENU, GLFW_KEY_M}};
    hotkeys = defaultHotkeys;

    defaultJson["high scores"]["classic"] = nlohmann::ordered_json::array();
    defaultJson["high scores"]["fourty lines"] =
        nlohmann::ordered_json::array();

    defaultJson["settings"]["record data"] = true;
    defaultJson["settings"]["Auto Repeat time"] = 0.033;
    defaultJson["settings"]["Delayed Auto Shift"] = 0.167;
    defaultJson["settings"]["Soft Drop Speed"] = 0.033;

    if (std::filesystem::exists("settings.json")) {
        std::ifstream file("settings.json");
        if (file.is_open()) {
            json = nlohmann::ordered_json::parse(file, nullptr, false);
            file.close();
        }

        if (!json.is_discarded() && json.contains("settings") &&
            json["settings"].contains("hotkeys")) {
            auto &j = json["settings"]["hotkeys"];
            hotkeys = j;
        }

        for (const auto &[key1, val1] : defaultJson.items()) {
            for (const auto &[key2, val2] : defaultJson.at(key1).items()) {
                if (!json.contains(key1) || !json[key1].contains(key2)) {
                    json[key1][key2] = defaultJson[key1].at(key2);
                }
            }
        }
        save();
    } else {
        json = defaultJson;
        hotkeys = defaultHotkeys;
        auto &j = json["settings"]["hotkeys"];
        j = defaultHotkeys;
        save();
    }
}

void Settings::save() {
    json["settings"]["hotkeys"] = hotkeys;
    std::ofstream file("settings.json");
    if (file.is_open()) {
        file << json.dump(1, '\t');
        file.close();
    }
}
void Settings::update(const Hotkeys_t &newHotkeys) {
    hotkeys = newHotkeys;
    save();
}
int Settings::getHotkey(HotkeyAction action) {
    return hotkeys[action];
}

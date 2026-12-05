#include "Settings.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <algorithm>
#include <functional>
#include <vector>

Settings::Settings() = default;

Settings &Settings::instance() {
    static Settings inst;
    return inst;
}

Settings &settings() {
    return Settings::instance();
}

const char *Settings::actionName(HotkeyAction action) const {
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

void Settings::populateDefaults() {
    defaultHotkeys_ = {{HotkeyAction::MOVE_RIGHT, GLFW_KEY_RIGHT},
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
    hotkeys_ = defaultHotkeys_;

    defaultJson_["high scores"]["classic"] = nlohmann::ordered_json::array();
    defaultJson_["high scores"]["fourty lines"] =
        nlohmann::ordered_json::array();
    defaultJson_["settings"]["record data"] = true;
    defaultJson_["settings"]["Auto Repeat time"] = 0.033;
    defaultJson_["settings"]["Delayed Auto Shift"] = 0.167;
    defaultJson_["settings"]["Soft Drop Speed"] = 0.033;
}

void Settings::loadFromJson() {
    if (!json_.contains("settings") || !json_["settings"].contains("hotkeys")) {
        return;
    }
    const auto &j = json_["settings"]["hotkeys"];

    // Hotkeys missing from the file keep their default
    if (j.is_array()) {
        // [["MOVE RIGHT", 262], ...]
        for (const auto &[action, key] : j.get<HotkeysList>()) {
            hotkeys_[action] = key;
        }
    } else if (j.is_object()) {
        // Older files: {"MOVE RIGHT": 262, ...}
        for (const auto &[action, key] : defaultHotkeys_) {
            if (j.contains(actionName(action))) {
                hotkeys_[action] = j.at(actionName(action));
            }
        }
    }
}

void Settings::onFirstRun() {
    hotkeys_ = defaultHotkeys_;
    json_["settings"]["hotkeys"] = defaultHotkeys_;
}

void Settings::cacheValues() {
    arr_ = json_.at("settings").at("Auto Repeat time");
    das_ = json_.at("settings").at("Delayed Auto Shift");
    sds_ = json_.at("settings").at("Soft Drop Speed");
    recordData_ = json_.at("settings").at("record data");
}

void Settings::save() {
    json_["settings"]["hotkeys"] = hotkeys_;
    engine::BaseSettings::save();
}

void Settings::update(const HotkeysList &newHotkeys) {
    hotkeys_ = newHotkeys;
    save();
}

int Settings::hotkey(HotkeyAction action) const {
    return hotkeys_.at(action);
}

double Settings::arr() const {
    return arr_;
}

double Settings::das() const {
    return das_;
}

double Settings::sds() const {
    return sds_;
}

bool Settings::recordData() const {
    return recordData_;
}

const nlohmann::ordered_json &Settings::highScores() const {
    return json_.at("high scores");
}

void Settings::recordScore(int score) {
    auto &j = json_.at("high scores").at("classic");
    auto records = j.get<std::vector<int>>();
    records.insert(std::upper_bound(records.begin(), records.end(), score,
                                    std::greater<int>()),
                   score);
    j = records;
    save();
}

void Settings::recordTime(double time) {
    auto &j = json_.at("high scores").at("fourty lines");
    auto records = j.get<std::vector<double>>();
    records.insert(std::upper_bound(records.begin(), records.end(), time),
                   time);
    j = records;
    save();
}

Settings &Settings::setDirectory(const std::filesystem::path &directory) {
    directory_ = directory;
    return *this;
}

std::string Settings::settingsFilePath() const {
    return (directory_ / "settings.json").string();
}

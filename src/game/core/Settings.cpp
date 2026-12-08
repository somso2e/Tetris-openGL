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

void Settings::populateDefaults() {
    addBinding(MOVE_RIGHT, "MOVE RIGHT", GLFW_KEY_RIGHT);
    addBinding(MOVE_LEFT, "MOVE LEFT", GLFW_KEY_LEFT);
    addBinding(SOFT_DROP, "SOFT DROP", GLFW_KEY_DOWN);
    addBinding(HARD_DROP, "HARD DROP", GLFW_KEY_SPACE);
    addBinding(ROTATE_R, "ROTATE R", GLFW_KEY_UP);
    addBinding(ROTATE_L, "ROTATE L", GLFW_KEY_Z);
    addBinding(ROTATE_180, "ROTATE 180", GLFW_KEY_A);
    addBinding(SWAP, "SWAP", GLFW_KEY_C);
    addBinding(PAUSE, "PAUSE", GLFW_KEY_P);
    addBinding(RESTART, "RESTART", GLFW_KEY_R);
    addBinding(OPEN_SETTINGS, "OPEN SETTINGS", GLFW_KEY_GRAVE_ACCENT);
    addBinding(MAIN_MENU, "MAIN MENU", GLFW_KEY_M);

    defaultJson_["high scores"]["classic"] = nlohmann::ordered_json::array();
    defaultJson_["high scores"]["fourty lines"] =
        nlohmann::ordered_json::array();
    defaultJson_["settings"]["record data"] = true;
    defaultJson_["settings"]["Auto Repeat time"] = 0.033;
    defaultJson_["settings"]["Delayed Auto Shift"] = 0.167;
    defaultJson_["settings"]["Soft Drop Speed"] = 0.033;
}

void Settings::cacheValues() {
    arr_ = json_.at("settings").at("Auto Repeat time");
    das_ = json_.at("settings").at("Delayed Auto Shift");
    sds_ = json_.at("settings").at("Soft Drop Speed");
    recordData_ = json_.at("settings").at("record data");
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

std::string Settings::bindingsPointer() const {
    return "/settings/hotkeys";
}

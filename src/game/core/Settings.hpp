#pragma once
#include "engine/core/BaseSettings.hpp"

#include <filesystem>
#include <map>
#include <string>

enum class HotkeyAction {
    MOVE_RIGHT,
    MOVE_LEFT,
    SOFT_DROP,
    HARD_DROP,
    ROTATE_R,
    ROTATE_L,
    ROTATE_180,
    SWAP,
    PAUSE,
    RESTART,
    OPEN_SETTINGS,
    MAIN_MENU,
    COUNT
};

NLOHMANN_JSON_SERIALIZE_ENUM(HotkeyAction,
                             {{HotkeyAction::MOVE_RIGHT, "MOVE RIGHT"},
                              {HotkeyAction::MOVE_LEFT, "MOVE LEFT"},
                              {HotkeyAction::SOFT_DROP, "SOFT DROP"},
                              {HotkeyAction::HARD_DROP, "HARD DROP"},
                              {HotkeyAction::ROTATE_R, "ROTATE R"},
                              {HotkeyAction::ROTATE_L, "ROTATE L"},
                              {HotkeyAction::ROTATE_180, "ROTATE 180"},
                              {HotkeyAction::SWAP, "SWAP"},
                              {HotkeyAction::PAUSE, "PAUSE"},
                              {HotkeyAction::RESTART, "RESTART"},
                              {HotkeyAction::OPEN_SETTINGS, "OPEN SETTINGS"},
                              {HotkeyAction::MAIN_MENU, "MAIN MENU"}})

// Action -> GLFW key, ordered like HotkeyAction
typedef std::map<HotkeyAction, int> HotkeysList;

class Settings : public engine::BaseSettings {
private:
    Settings();

public:
    static Settings &instance();

    static constexpr int NUM_OF_TOP_SCORES = 10;

    // Folder settings.json is in, the working folder by default. Set it before
    // init().
    Settings &setDirectory(const std::filesystem::path &directory);

    HotkeysList hotkeys_;
    HotkeysList defaultHotkeys_;

    void save() override;
    // Replaces the hotkeys and saves them to the file
    void update(const HotkeysList &newHotkeys);
    int hotkey(HotkeyAction action) const;
    const char *actionName(HotkeyAction action) const;

    double arr() const;
    double das() const;
    double sds() const;
    bool recordData() const;
    const nlohmann::ordered_json &highScores() const;
    // Add a result to the high scores and save. Scores are kept highest
    // first, times lowest first.
    void recordScore(int score);
    void recordTime(double time);

protected:
    std::string settingsFilePath() const override;
    void populateDefaults() override;
    void loadFromJson() override;
    void onFirstRun() override;
    void cacheValues() override;

private:
    double arr_ = 0.0;
    double das_ = 0.0;
    double sds_ = 0.0;
    bool recordData_ = true;
    std::filesystem::path directory_ = ".";
};

Settings &settings();

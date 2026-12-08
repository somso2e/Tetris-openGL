#pragma once
#include "engine/core/BaseSettings.hpp"

#include <filesystem>
#include <map>
#include <string>

enum HotkeyAction {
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

using HotkeysList = engine::BaseSettings::Bindings;

class Settings : public engine::BaseSettings {
private:
    Settings();

public:
    static Settings &instance();

    static constexpr int NUM_OF_TOP_SCORES = 10;

    Settings &setDirectory(const std::filesystem::path &directory);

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
    void cacheValues() override;
    std::string bindingsPointer() const override;

private:
    double arr_ = 0.0;
    double das_ = 0.0;
    double sds_ = 0.0;
    bool recordData_ = true;
    std::filesystem::path directory_ = ".";
};

Settings &settings();

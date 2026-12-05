#include "BaseSettings.hpp"

#include <filesystem>
#include <fstream>

namespace engine {

BaseSettings::BaseSettings() = default;

BaseSettings::~BaseSettings() = default;

void BaseSettings::init() {
    populateDefaults();

    const std::string path = settingsFilePath();

    if (std::filesystem::exists(path)) {
        std::ifstream file(path);
        if (file.is_open()) {
            json_ = nlohmann::ordered_json::parse(file, nullptr, false);
            file.close();
        }
        if (json_.is_discarded()) {
            // Unreadable file, start over from the defaults
            json_ = nlohmann::ordered_json::object();
        } else {
            loadFromJson();
        }

        // Merge defaults for any missing keys
        for (const auto &[key1, val1] : defaultJson_.items()) {
            if (val1.is_object()) {
                for (const auto &[key2, val2] : val1.items()) {
                    if (!json_.contains(key1) || !json_[key1].contains(key2)) {
                        json_[key1][key2] = val2;
                    }
                }
            }
        }
    } else {
        json_ = defaultJson_;
        onFirstRun();
    }
    save();

    cacheValues();
}

void BaseSettings::save() {
    std::ofstream file(settingsFilePath());
    if (file.is_open()) {
        file << json_.dump(1, '\t');
        file.close();
    }
}

std::string BaseSettings::settingsFilePath() const {
    return "settings.json";
}

void BaseSettings::loadFromJson() {
}

void BaseSettings::onFirstRun() {
}

void BaseSettings::cacheValues() {
}

}  // namespace engine

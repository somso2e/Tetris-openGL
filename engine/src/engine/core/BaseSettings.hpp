#pragma once
#include <nlohmann/json.hpp>

#include <string>

namespace engine {

// Loads and saves a json settings file. Derived classes provide the defaults
// and turn the json into typed values.
class BaseSettings {
public:
    virtual ~BaseSettings();

    BaseSettings(const BaseSettings &) = delete;
    BaseSettings &operator=(const BaseSettings &) = delete;

    nlohmann::ordered_json json_;
    nlohmann::ordered_json defaultJson_;

    // Reads the file, filling in missing keys from the defaults, or creates it
    // on the first run
    virtual void init();
    virtual void save();

protected:
    BaseSettings();

    virtual std::string settingsFilePath() const;
    virtual void populateDefaults() = 0;
    virtual void loadFromJson();
    virtual void onFirstRun();
    // Copies values out of json_ into members after loading
    virtual void cacheValues();
};

}  // namespace engine

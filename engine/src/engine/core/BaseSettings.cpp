#include "BaseSettings.hpp"

#include "UserInput.hpp"

#include <filesystem>
#include <fstream>

namespace engine {

BaseSettings::BaseSettings() = default;

BaseSettings::~BaseSettings() = default;

void BaseSettings::init() {
    populateDefaults();
    bindings_ = defaultBindings_;

    const std::string path = settingsFilePath();

    if (std::filesystem::exists(path)) {
        std::ifstream file(path);
        if (file.is_open()) {
            json_ = nlohmann::ordered_json::parse(file, nullptr, false);
            file.close();
        }
        if (json_.is_discarded()) {
            json_ = nlohmann::ordered_json::object();
        } else {
            loadFromJson();
            loadBindings();
        }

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
    bindInput();
}

void BaseSettings::save() {
    if (!bindingNames_.empty()) {
        auto array = nlohmann::ordered_json::array();
        for (const auto &[id, key] : bindings_) {
            array.push_back(
                nlohmann::ordered_json::array({bindingNames_.at(id), key}));
        }
        json_[nlohmann::ordered_json::json_pointer(bindingsPointer())] = array;
    }

    std::ofstream file(settingsFilePath());
    if (file.is_open()) {
        file << json_.dump(1, '\t');
        file.close();
    }
}

const BaseSettings::Bindings &BaseSettings::bindings() const {
    return bindings_;
}

const BaseSettings::Bindings &BaseSettings::defaultBindings() const {
    return defaultBindings_;
}

int BaseSettings::binding(int id) const {
    return bindings_.at(id);
}

const std::string &BaseSettings::bindingName(int id) const {
    return bindingNames_.at(id);
}

void BaseSettings::setBindings(const Bindings &bindings) {
    bindings_ = bindings;
    save();
    bindInput();
}

void BaseSettings::addBinding(int id, const std::string &name, int defaultKey) {
    bindingNames_[id] = name;
    defaultBindings_[id] = defaultKey;
}

std::string BaseSettings::bindingsPointer() const {
    return "/bindings";
}

void BaseSettings::loadBindings() {
    const nlohmann::ordered_json::json_pointer pointer(bindingsPointer());
    if (!json_.contains(pointer)) {
        return;
    }
    const auto &j = json_.at(pointer);

    std::map<std::string, int> keysByName;
    for (const auto &entry : j) {
        if (entry.is_array() && entry.size() == 2 && entry[0].is_string() &&
            entry[1].is_number_integer()) {
            keysByName[entry[0].get<std::string>()] = entry[1].get<int>();
        }
    }
    for (const auto &[id, name] : bindingNames_) {
        const auto it = keysByName.find(name);
        if (it != keysByName.end()) {
            bindings_[id] = it->second;
        }
    }
}

void BaseSettings::bindInput() const {
    for (const auto &[id, key] : bindings_) {
        userInput().bind(id, key);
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

#pragma once
#include <nlohmann/json.hpp>

#include <map>
#include <string>

namespace engine {

class BaseSettings {
public:
    virtual ~BaseSettings();

    BaseSettings(const BaseSettings &) = delete;
    BaseSettings &operator=(const BaseSettings &) = delete;

    nlohmann::ordered_json json_;
    nlohmann::ordered_json defaultJson_;

    virtual void init();
    virtual void save();

    using Bindings = std::map<int, int>;

    const Bindings &bindings() const;
    const Bindings &defaultBindings() const;
    int binding(int id) const;
    const std::string &bindingName(int id) const;
    void setBindings(const Bindings &bindings);

protected:
    BaseSettings();

    void addBinding(int id, const std::string &name, int defaultKey);
    // JSON pointer to where the bindings are kept in the file
    virtual std::string bindingsPointer() const;

    virtual std::string settingsFilePath() const;
    virtual void populateDefaults() = 0;
    virtual void loadFromJson();
    virtual void onFirstRun();
    virtual void cacheValues();

private:
    void loadBindings();
    void bindInput() const;

    Bindings bindings_;
    Bindings defaultBindings_;
    std::map<int, std::string> bindingNames_;
};

}  // namespace engine

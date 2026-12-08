#pragma once
#include "engine/core/Application.hpp"
#include "engine/graphics/Font.hpp"
#include "game/ui/ScreenManager.hpp"
#include "Logic.hpp"

#include <filesystem>

class Application final : public engine::Application {
public:
    explicit Application(const std::filesystem::path &baseDir);

    engine::Font &smallFont();
    engine::Font &bigFont();

    Logic &logic();

private:
    int onStart() override;
    void onUpdate(double deltaTime) override;
    void onRender() override;

    // Destroyed in reverse order: the screen manager goes first, its labels
    // keep pointers to the fonts
    engine::Font smallFont_;
    engine::Font bigFont_;
    Logic logic_;
    ScreenManager screenManager_;
};

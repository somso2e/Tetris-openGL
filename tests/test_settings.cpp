#include <gtest/gtest.h>
#include "graphics/Settings.hpp"
#include <GLFW/glfw3.h>
#include <filesystem>
#include <fstream>

class SettingsTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Clear existing file
        if (std::filesystem::exists("settings.json")) {
            std::filesystem::remove("settings.json");
        }
        Settings::init();
    }

    void TearDown() override {
        if (std::filesystem::exists("settings.json")) {
            std::filesystem::remove("settings.json");
        }
    }
};

TEST_F(SettingsTest, InitializationCreatesDefaultFile) {
    EXPECT_TRUE(std::filesystem::exists("settings.json"));
    EXPECT_EQ(Settings::getHotkey(HotkeyAction::MOVE_RIGHT), GLFW_KEY_RIGHT);
    EXPECT_EQ(Settings::getHotkey(HotkeyAction::MOVE_LEFT), GLFW_KEY_LEFT);
}

TEST_F(SettingsTest, ChangingHotkeysAndPersistence) {
    // Change a hotkey
    Settings::hotkeys[HotkeyAction::MOVE_RIGHT] = GLFW_KEY_D;
    Settings::save();

    // Verify it changed in memory
    EXPECT_EQ(Settings::getHotkey(HotkeyAction::MOVE_RIGHT), GLFW_KEY_D);

    // Re-initialize to simulate opening app again
    Settings::hotkeys.clear();
    Settings::init();

    // Verify it persisted from file
    EXPECT_EQ(Settings::getHotkey(HotkeyAction::MOVE_RIGHT), GLFW_KEY_D);
    EXPECT_EQ(Settings::getHotkey(HotkeyAction::MOVE_LEFT), GLFW_KEY_LEFT); // Unchanged
}

TEST_F(SettingsTest, ResetToDefault) {
    for (auto& [action, key] : Settings::hotkeys) {
        key = GLFW_KEY_UNKNOWN;
    }
    Settings::save();
    
    Settings::hotkeys = Settings::defaultHotkeys;
    Settings::save();
    EXPECT_EQ(Settings::getHotkey(HotkeyAction::MOVE_RIGHT), GLFW_KEY_RIGHT);
}

TEST_F(SettingsTest, DetectConflicts) {
    // If we bind two actions to the same key, we should ideally handle it.
    // The current simple implementation doesn't throw on conflict, but we can verify our API can check.
    // Here we'll simulate a conflict check
    auto checkConflict = [](int key) {
        int count = 0;
        for (const auto& [action, k] : Settings::hotkeys) {
            if (k == key) count++;
        }
        return count > 1;
    };
    
    EXPECT_FALSE(checkConflict(GLFW_KEY_RIGHT));
    
    // Create conflict
    Settings::hotkeys[HotkeyAction::MOVE_LEFT] = GLFW_KEY_RIGHT;
    
    EXPECT_TRUE(checkConflict(GLFW_KEY_RIGHT));
}

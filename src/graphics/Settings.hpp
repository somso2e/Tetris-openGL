#pragma once

#include <nlohmann/json.hpp>

#include <map>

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

typedef std::map<HotkeyAction, int> Hotkeys_t;

class Settings {
public:
    static Hotkeys_t hotkeys;
    static Hotkeys_t defaultHotkeys;
    static nlohmann::ordered_json json;
    static nlohmann::ordered_json defaultJson;

    static void init();
    static void save();
    static void update(const Hotkeys_t &newHotkeys);

    static int getHotkey(HotkeyAction action);
    static const char *getActionName(HotkeyAction action);
};

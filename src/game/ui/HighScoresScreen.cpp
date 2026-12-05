#include "HighScoresScreen.hpp"

#include "engine/utils/utils.hpp"
#include "game/core/Settings.hpp"
#include "ScreenManager.hpp"

#include <algorithm>
#include <array>
#include <string>
#include <vector>

using AppState = ScreenManager::AppState;

HighScoresScreen::HighScoresScreen(ScreenManager &screenManager)
    : Screen(screenManager)
    , backBtn_(engine::LabeledBox(screenManager_.smallText())) {
    const auto &font = screenManager_.smallText();
    const char *gameModes[] = {"CLASSIC", "40 LINES"};

    // Size of one cell of the table
    static const auto size =
        glm::vec2(SETTINGS_BOX_SIZE.x, engine::relative(0.0f, 1.0f / 12).y);
    // Top left corner of the table
    static const auto tablePos =
        engine::relative(0.5f, 0.0f) - glm::vec2(size.x, 0.0f);

    for (int g = 0; g < N_GAME_MODES; g++) {
        auto pos = tablePos + glm::vec2(g * size.x, 0.0f);

        headers_.emplace_back(font);
        headers_.back()
            .setText(gameModes[g])
            .setPosition(pos)
            .setSize(size)
            .setColor(Color::GRAY3)
            .setTextSize(DEFAULT_FONT_SIZE)
            .setPadding(2.5f);
        pos.y += size.y;

        for (int i = 0; i < Settings::NUM_OF_TOP_SCORES; i++) {
            scores_[g].emplace_back(font);
            scores_[g]
                .back()
                .setPosition(pos)
                .setSize(size)
                .setColor(Color::GRAY1)
                .setTextSize(DEFAULT_FONT_SIZE)
                .setPadding(2.5f);
            pos.y += size.y;
        }
    }

    backBtn_.setText("BACK")
        .setPosition(tablePos + glm::vec2(0.0f, 11 * size.y))
        .setSize(size * glm::vec2(N_GAME_MODES, 1.0f))
        .setColor(Color::GRAY1)
        .setTextSize(DEFAULT_FONT_SIZE)
        .setBorderColor(Color::GRAY3)
        .setBorderThickness(5.0f)
        .setPadding(5.0f);

    update();
}

void HighScoresScreen::update() {
    const auto &recordsList = settings().highScores();

    const auto classic = recordsList.at("classic").get<std::vector<int>>();
    const auto fourtyLines =
        recordsList.at("fourty lines").get<std::vector<double>>();

    for (int i = 0; i < Settings::NUM_OF_TOP_SCORES; i++) {
        scores_[0][i].setText(
            i < (int)classic.size() ? std::to_string(classic.at(i)) : "-");
        scores_[1][i].setText(i < (int)fourtyLines.size()
                                  ? engine::time2str(fourtyLines.at(i))
                                  : "--:--:---");
    }
}

void HighScoresScreen::render() {
    for (auto &header : headers_) {
        header.draw();
    }
    for (auto &column : scores_) {
        for (auto &score : column) {
            score.draw();
        }
    }
    backBtn_.draw();
}

void HighScoresScreen::processInput() {
    if (screenManager_.userInput().isKeyPressed(GLFW_KEY_ENTER)) {
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

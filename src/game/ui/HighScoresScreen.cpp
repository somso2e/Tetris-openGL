#include "HighScoresScreen.hpp"

#include "engine/core/UserInput.hpp"
#include "engine/utils/utils.hpp"
#include "game/core/Settings.hpp"
#include "Layout.hpp"
#include "ScreenManager.hpp"

#include <array>
#include <string>
#include <vector>

using AppState = ScreenManager::AppState;

HighScoresScreen::HighScoresScreen(ScreenManager &screenManager)
    : AbstractScreen(screenManager) {
    const auto &font = screenManager_.smallFont();
    const char *gameModes[] = {"CLASSIC", "40 LINES"};

    constexpr glm::vec2 size = layout::TABLE_CELL_SIZE;

    for (int g = 0; g < N_GAME_MODES; g++) {
        auto pos = layout::TABLE_POS + glm::vec2(g * size.x, 0.0f);

        headers_.emplace_back();
        headers_.back()
            .setFont(&screenManager_.smallFont())
            .setText(gameModes[g])
            .setPosition(pos)
            .setSize(size)
            .setColor(Color::GRAY3)
            .setTextSize(layout::FONT_SIZE)
            .setPadding(2.5f);
        pos.y += size.y;

        for (int i = 0; i < Settings::NUM_OF_TOP_SCORES; i++) {
            scores_[g].emplace_back();
            scores_[g]
                .back()
                .setFont(&screenManager_.smallFont())
                .setPosition(pos)
                .setSize(size)
                .setColor(Color::GRAY1)
                .setTextSize(layout::FONT_SIZE)
                .setPadding(2.5f);
            pos.y += size.y;
        }
    }

    backBtn_.setText("BACK")
        .setFont(&screenManager_.smallFont())
        .setPosition(layout::TABLE_POS + glm::vec2(0.0f, 11 * size.y))
        .setSize(size * glm::vec2(N_GAME_MODES, 1.0f))
        .setColor(Color::GRAY1)
        .setTextSize(layout::FONT_SIZE)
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
    if (engine::userInput().isKeyPressed(GLFW_KEY_ENTER)) {
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

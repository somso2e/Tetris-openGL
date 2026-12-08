#include "GameScreen.hpp"

#include "engine/graphics/Color.hpp"
#include "engine/utils/utils.hpp"
#include "game/core/Settings.hpp"
#include "Layout.hpp"
#include "ScreenManager.hpp"

#include <string>

using AppState = ScreenManager::AppState;

GameScreen::GameScreen(ScreenManager &screenManager)
    : AbstractScreen(screenManager)
    , emptyCellTextureID_(0)
    , gridTextureID_(0) {
    emptyCellTextureID_ = engine::renderer().loadTexture(
        screenManager_.resourcePath("res/textures/EmptyCell.png").c_str());
    gridTextureID_ = engine::renderer().loadTexture(
        screenManager_.resourcePath("res/textures/Grid.png").c_str());

    cell_.setSize(CELL_SIZE);

    scoreBox_.setPosition(SCORE_WINDOW_POS)
        .setSize(4 * CELL_SIZE)
        .setTextureID(gridTextureID_);

    // CLASSIC
    scoreText_.setPosition(SCORE_WINDOW_POS + glm::vec2(CELL_SIZE * 2))
        .setFont(&screenManager_.smallFont())
        .setSize(layout::FONT_SIZE)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);

    // 40 LINES
    linesText_.setPosition(SCORE_WINDOW_POS + CELL_SIZE * glm::vec2(2, 1.5))
        .setFont(&screenManager_.smallFont())
        .setSize(layout::FONT_SIZE * 0.9f)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);
    timeText_.setFont(&screenManager_.smallFont())
        .setPosition(SCORE_WINDOW_POS + glm::vec2(CELL_SIZE * 2) +
                     glm::vec2(0, layout::FONT_SIZE * 0.9f * 1.5f))
        .setSize(layout::FONT_SIZE * 0.7f)
        .setHorizontalAlignment(engine::Font::HorizontalAlignment::CENTER)
        .setVerticalAlignment(engine::Font::VerticalAlignment::CENTER);
}

void GameScreen::update() {
    Logic &logic = screenManager_.logic();
    logic.update(screenManager_.deltaTime());

    const auto status = logic.getStatus();
    if (status == Logic::Status::PLAYING) {
        return;
    }

    if (logic.getGameMode() == Logic::GameMode::CLASSIC) {
        settings().recordScore(logic.getScore());
    } else if (status == Logic::Status::YOU_WON) {
        settings().recordTime(logic.getElapsedTime());
    }

    screenManager_.setState(status == Logic::Status::YOU_WON
                                ? AppState::YOU_WON
                                : AppState::GAME_OVER);
}

void GameScreen::restart() {
    screenManager_.logic().reset();
    screenManager_.setState(AppState::COUNTDOWN);
}

void GameScreen::render() {
    updateMaps();

    drawGrid(nextPiecesMap_, NEXT_TETROMINOES_POS);
    drawGrid(displayMap_, MAIN_MAP_POS);
    drawGrid(heldPieceMap_, HELD_TETROMINO_POS);

    renderScoreBox();
}

void GameScreen::processInput() {
    engine::UserInput &userInput = engine::userInput();
    Logic &logic = screenManager_.logic();

    const Settings &s = settings();
    const double ARR = s.arr();
    const double DAS = s.das();
    const double SDS = s.sds();

    if (userInput.isHotkeyHeld(HotkeyAction::SOFT_DROP, SDS, 0)) {
        logic.input(Logic::Action::SOFT_DROP);
    } else if (userInput.isHotkeyHeld(HotkeyAction::MOVE_RIGHT, ARR, DAS)) {
        logic.input(Logic::Action::MOVE_RIGHT);

    } else if (userInput.isHotkeyHeld(HotkeyAction::MOVE_LEFT, ARR, DAS)) {
        logic.input(Logic::Action::MOVE_LEFT);
    }

    if (userInput.isHotkeyPressed(HotkeyAction::ROTATE_R)) {
        logic.input(Logic::Action::ROTATE_R);
    } else if (userInput.isHotkeyPressed(HotkeyAction::ROTATE_L)) {
        logic.input(Logic::Action::ROTATE_L);
    } else if (userInput.isHotkeyPressed(HotkeyAction::ROTATE_180)) {
        logic.input(Logic::Action::ROTATE_180);
    }

    if (userInput.isHotkeyPressed(HotkeyAction::HARD_DROP)) {
        logic.input(Logic::Action::HARD_DROP);
    }

    if (userInput.isHotkeyPressed(HotkeyAction::SWAP)) {
        logic.input(Logic::Action::SWAP);
    }

    if (userInput.isHotkeyPressed(HotkeyAction::RESTART)) {
        restart();
    }

    if (userInput.isHotkeyPressed(HotkeyAction::PAUSE)) {
        screenManager_.setState(AppState::PAUSE);
    }

    if (userInput.isHotkeyPressed(HotkeyAction::MAIN_MENU)) {
        restart();
        screenManager_.setState(AppState::MAIN_MENU);
    }

    if (userInput.isHotkeyPressed(HotkeyAction::OPEN_SETTINGS)) {
        screenManager_.setState(AppState::HOTKEY_MENU);
    }
}

void GameScreen::updateMaps() {
    Logic &logic = screenManager_.logic();

    displayMap_ = logic.getMap();

    const auto ghost = logic.getGhost();
    for (const auto &block : ghost.blocks) {
        Point pos = block + ghost.pos;
        displayMap_.at(pos.x).at(pos.y) = Color::GRAY;
    }

    const auto &active = logic.getActiveTetromino();
    for (const auto &block : active.blocks) {
        Point pos = block + active.pos;
        displayMap_.at(pos.x).at(pos.y) = active.color;
    }

    // Map of the next queue
    for (auto &column : nextPiecesMap_) {
        column.fill(Color::EMPTY);
    }
    const auto &nextQueue = logic.getNextQueue();
    for (uint32_t i = 0; i < Logic::N_NEXT_TETROMINOES; i++) {
        for (const auto &block : nextQueue.at(i).blocks) {
            Point pos = block + Point(1, 1 + 3 * i);
            nextPiecesMap_.at(pos.x).at(pos.y) = nextQueue.at(i).color;
        }
    }

    // Map of the held tetromino
    for (auto &column : heldPieceMap_) {
        column.fill(Color::EMPTY);
    }
    if (const auto held = logic.getHeldTetromino()) {
        for (const auto &block : held->blocks) {
            Point pos = block + Point(1, 1);
            heldPieceMap_.at(pos.x).at(pos.y) = held->color;
        }
    }
}

void GameScreen::renderScoreBox() {
    Logic &logic = screenManager_.logic();

    scoreBox_.draw();

    if (logic.getGameMode() == Logic::GameMode::CLASSIC) {
        scoreText_
            .setText("SCORE:\n" + std::to_string(logic.getScore()) +
                     "\nLEVEL:\n" + std::to_string(logic.getLevel()))
            .draw();
    } else if (logic.getGameMode() == Logic::GameMode::FOURTY_LINES) {
        linesText_
            .setText("Lines:\n" + std::to_string(logic.getTotalLinesCleared()) +
                     " /40\nTime:")
            .draw();
        timeText_.setText(engine::time2str(logic.getElapsedTime())).draw();
    }
}

template <std::size_t size_x, std::size_t size_y>
void GameScreen::drawGrid(const ColorGrid<size_x, size_y> &grid,
                          const glm::vec2 offset) {
    for (int j = 0; j < (int)grid.at(0).size(); j++) {
        for (int i = 0; i < (int)grid.size(); i++) {
            const auto &color = grid.at(i).at(j);
            const bool empty = color == Color::EMPTY;
            cell_.setPosition(glm::vec2(i * CELL_SIZE, j * CELL_SIZE) + offset)
                .setColor(empty ? engine::color::WHITE : color)
                .setTextureID(empty ? gridTextureID_ : emptyCellTextureID_)
                .draw();
        }
    }
}

#include "engine/PybindGlm.hpp"
#include "game/core/Application.hpp"
#include "game/core/Logic.hpp"
#include "game/core/Settings.hpp"
#include "game/core/Tetromino.hpp"

#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <array>
#include <filesystem>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

namespace py = pybind11;

namespace {

template <std::size_t size_x, std::size_t size_y>
using BoolGrid = Grid<size_x, size_y, bool>;

template <std::size_t size_x, std::size_t size_y>
BoolGrid<size_x, size_y> toBoolGrid(const ColorGrid<size_x, size_y> &grid) {
    BoolGrid<size_x, size_y> result{};
    for (std::size_t x = 0; x < size_x; x++) {
        for (std::size_t y = 0; y < size_y; y++) {
            result[x][y] = grid[x][y] != Color::EMPTY;
        }
    }
    return result;
}

template <std::size_t size_x, std::size_t size_y>
py::array_t<float> toArray(const ColorGrid<size_x, size_y> &grid) {
    py::array_t<float> array({size_x, size_y, std::size_t(4)});
    auto view = array.mutable_unchecked<3>();
    for (std::size_t x = 0; x < size_x; x++) {
        for (std::size_t y = 0; y < size_y; y++) {
            for (int c = 0; c < 4; c++) {
                view(x, y, c) = grid[x][y][c];
            }
        }
    }
    return array;
}

template <std::size_t size_x, std::size_t size_y>
py::array_t<bool> toArray(const BoolGrid<size_x, size_y> &grid) {
    py::array_t<bool> array({size_x, size_y});
    auto view = array.mutable_unchecked<2>();
    for (std::size_t x = 0; x < size_x; x++) {
        for (std::size_t y = 0; y < size_y; y++) {
            view(x, y) = grid[x][y];
        }
    }
    return array;
}

Logic::ColorMap displayMap(const Logic &logic) {
    Logic::ColorMap map = logic.getMap();
    const Tetromino &active = logic.getActiveTetromino();
    for (const Point &block : active.blocks) {
        const Point pos = block + active.pos;
        if (pos.x < Logic::MAP_COLUMNS && pos.y < Logic::MAP_ROWS) {
            map[pos.x][pos.y] = active.color;
        }
    }
    return map;
}

// Point is unsigned, so offsets like (-1, 0) are stored wrapped around.
// Python gets them back as signed numbers.
glm::ivec2 toSigned(const Point &point) {
    return glm::ivec2(point);
}

void bindTetromino(py::module_ &m) {
    py::enum_<TetrominoType>(m, "TetrominoType")
        .value("I", TetrominoType::I)
        .value("O", TetrominoType::O)
        .value("J", TetrominoType::J)
        .value("L", TetrominoType::L)
        .value("T", TetrominoType::T)
        .value("S", TetrominoType::S)
        .value("Z", TetrominoType::Z);

    py::class_<Tetromino>(m, "Tetromino")
        .def_property_readonly("blocks",
                               [](const Tetromino &tetromino) {
                                   std::array<glm::ivec2, 4> blocks;
                                   for (std::size_t i = 0; i < 4; i++) {
                                       blocks[i] =
                                           toSigned(tetromino.blocks[i]);
                                   }
                                   return blocks;
                               })
        .def_readonly("color", &Tetromino::color)
        .def_readonly("type", &Tetromino::type)
        .def_property_readonly("pos",
                               [](const Tetromino &tetromino) {
                                   return toSigned(tetromino.pos);
                               })
        .def_readonly("rotation", &Tetromino::rotation)
        .def_readonly("placed", &Tetromino::placed)
        .def("__repr__", [](const Tetromino &tetromino) {
            const auto pos = toSigned(tetromino.pos);
            return "<Tetromino " +
                   py::str(py::cast(tetromino.type)).cast<std::string>() +
                   " at (" + std::to_string(pos.x) + ", " +
                   std::to_string(pos.y) + ")>";
        });

    m.attr("TETROMINOES") = py::cast(TETROMINOES);
}

void bindLogic(py::module_ &m) {
    py::class_<Logic> logic(m, "Logic");

    py::enum_<Logic::GameMode>(logic, "GameMode")
        .value("CLASSIC", Logic::GameMode::CLASSIC)
        .value("FOURTY_LINES", Logic::GameMode::FOURTY_LINES);
    py::enum_<Logic::Status>(logic, "Status")
        .value("PLAYING", Logic::Status::PLAYING)
        .value("GAME_OVER", Logic::Status::GAME_OVER)
        .value("YOU_WON", Logic::Status::YOU_WON);
    py::enum_<Logic::Action>(logic, "Action")
        .value("MOVE_RIGHT", Logic::Action::MOVE_RIGHT)
        .value("MOVE_LEFT", Logic::Action::MOVE_LEFT)
        .value("SOFT_DROP", Logic::Action::SOFT_DROP)
        .value("HARD_DROP", Logic::Action::HARD_DROP)
        .value("ROTATE_R", Logic::Action::ROTATE_R)
        .value("ROTATE_L", Logic::Action::ROTATE_L)
        .value("ROTATE_180", Logic::Action::ROTATE_180)
        .value("SWAP", Logic::Action::SWAP);

    logic.attr("MAP_COLUMNS") = py::int_(Logic::MAP_COLUMNS);
    logic.attr("MAP_ROWS") = py::int_(Logic::MAP_ROWS);
    logic.attr("N_NEXT_TETROMINOES") = py::int_(Logic::N_NEXT_TETROMINOES);

    logic.def(py::init<>())
        .def("reset", &Logic::reset)
        .def("update", &Logic::update, py::arg("delta_time"))
        .def("input", &Logic::input, py::arg("action"))
        .def("seed", &Logic::setSeed, py::arg("seed"),
             "Makes the order of the pieces repeatable. Call before reset().")
        .def("copy",
             [](const Logic &logic) {
                 return Logic(logic);
             })
        .def("__copy__",
             [](const Logic &logic) {
                 return Logic(logic);
             })
        .def("__deepcopy__",
             [](const Logic &logic, py::dict) {
                 return Logic(logic);
             })
        .def_property("game_mode", &Logic::getGameMode, &Logic::setGameMode)
        .def_property_readonly("status", &Logic::getStatus)
        .def_property_readonly("map",
                               [](const Logic &logic) {
                                   return toArray(logic.getMap());
                               })
        .def_property_readonly("display_map",
                               [](const Logic &logic) {
                                   return toArray(displayMap(logic));
                               })
        .def_property_readonly("boolmap",
                               [](const Logic &logic) {
                                   return toArray(toBoolGrid(logic.getMap()));
                               })
        .def_property_readonly("active_tetromino",
                               [](const Logic &logic) {
                                   return logic.getActiveTetromino();
                               })
        .def_property_readonly("ghost", &Logic::getGhost)
        .def_property_readonly("held_tetromino", &Logic::getHeldTetromino)
        .def_property_readonly("next_tetrominoes",
                               [](const Logic &logic) {
                                   return logic.getNextQueue();
                               })
        .def_property_readonly("elapsed_time", &Logic::getElapsedTime)
        .def_property_readonly("score", &Logic::getScore)
        .def_property_readonly("level", &Logic::getLevel)
        .def_property_readonly("lines_cleared", &Logic::getTotalLinesCleared);
}

std::map<HotkeyAction, int> byAction(const HotkeysList &bindings) {
    std::map<HotkeyAction, int> result;
    for (const auto &[id, key] : bindings) {
        result[static_cast<HotkeyAction>(id)] = key;
    }
    return result;
}

void bindSettings(py::module_ &m) {
    py::enum_<HotkeyAction>(m, "HotkeyAction")
        .value("MOVE_RIGHT", HotkeyAction::MOVE_RIGHT)
        .value("MOVE_LEFT", HotkeyAction::MOVE_LEFT)
        .value("SOFT_DROP", HotkeyAction::SOFT_DROP)
        .value("HARD_DROP", HotkeyAction::HARD_DROP)
        .value("ROTATE_R", HotkeyAction::ROTATE_R)
        .value("ROTATE_L", HotkeyAction::ROTATE_L)
        .value("ROTATE_180", HotkeyAction::ROTATE_180)
        .value("SWAP", HotkeyAction::SWAP)
        .value("PAUSE", HotkeyAction::PAUSE)
        .value("RESTART", HotkeyAction::RESTART)
        .value("OPEN_SETTINGS", HotkeyAction::OPEN_SETTINGS)
        .value("MAIN_MENU", HotkeyAction::MAIN_MENU);

    // A singleton: Python never owns or deletes it
    py::class_<Settings, std::unique_ptr<Settings, py::nodelete>>(m, "Settings")
        .def(
            "set_directory",
            [](Settings &settings, const std::string &directory) -> Settings & {
                return settings.setDirectory(directory);
            },
            py::arg("directory"), py::return_value_policy::reference)
        .def("init",
             [](Settings &settings) {
                 settings.init();
             })
        .def("save", &Settings::save)
        .def(
            "update",
            [](Settings &settings, const std::map<HotkeyAction, int> &hotkeys) {
                HotkeysList bindings(hotkeys.begin(), hotkeys.end());
                settings.setBindings(bindings);
            },
            py::arg("hotkeys"))
        .def(
            "hotkey",
            [](const Settings &settings, HotkeyAction action) {
                return settings.binding(action);
            },
            py::arg("action"))
        .def(
            "action_name",
            [](const Settings &settings, HotkeyAction action) {
                return settings.bindingName(action);
            },
            py::arg("action"))
        .def("record_score", &Settings::recordScore, py::arg("score"))
        .def("record_time", &Settings::recordTime, py::arg("time"))
        .def_property_readonly("hotkeys",
                               [](const Settings &settings) {
                                   return byAction(settings.bindings());
                               })
        .def_property_readonly("default_hotkeys",
                               [](const Settings &settings) {
                                   return byAction(settings.defaultBindings());
                               })
        .def_property_readonly("arr", &Settings::arr)
        .def_property_readonly("das", &Settings::das)
        .def_property_readonly("sds", &Settings::sds)
        .def_property_readonly("record_data", &Settings::recordData)
        .def_property_readonly("high_scores", [](const Settings &settings) {
            return py::module_::import("json").attr("loads")(
                settings.highScores().dump());
        });

    m.def("settings", &settings, py::return_value_policy::reference);
}

// Every distinct hard drop of the active piece, simulated on copies of the
// logic. Mirrors placements_python() in ai/tetris_env.py.

constexpr int N_ROTATIONS = 4;
constexpr int N_FEATURES =
    5;  // lines, holes, bumpiness, aggregate height, max height

py::dict findPlacements(const Logic &logic) {
    constexpr int columns = Logic::MAP_COLUMNS;
    constexpr int rows = Logic::MAP_ROWS;
    constexpr int cells = columns * rows;

    std::vector<int64_t> actions;
    std::vector<Logic> results;
    std::vector<bool> boards;  // row 0 at the top, like boolmap.T
    std::vector<int32_t> lines, heights, holes;
    std::vector<bool> gameOver;
    std::vector<float> features;
    std::unordered_set<std::string> seen;

    const int rotations =
        logic.getActiveTetromino().type == TetrominoType::O ? 1 : N_ROTATIONS;
    for (int rotation = 0; rotation < rotations; rotation++) {
        Logic piece = logic;
        for (int i = 0; i < rotation; i++) {
            piece.input(Logic::Action::ROTATE_R);
        }
        while (true) {
            const Point before = piece.getActiveTetromino().pos;
            piece.input(Logic::Action::MOVE_LEFT);
            if (piece.getActiveTetromino().pos == before) {
                break;
            }
        }
        for (int column = 0; column < columns; column++) {
            if (column > 0) {
                const Point before = piece.getActiveTetromino().pos;
                piece.input(Logic::Action::MOVE_RIGHT);
                if (piece.getActiveTetromino().pos == before) {
                    break;
                }
            }
            Logic after = piece;
            const uint32_t linesBefore = after.getTotalLinesCleared();
            after.input(Logic::Action::HARD_DROP);
            after.update(0.0);  // locks the piece and spawns the next
            after.update(0.0);  // clears the full rows

            const auto &map = after.getMap();
            std::string key(cells, '\0');
            for (int y = 0; y < rows; y++) {
                for (int x = 0; x < columns; x++) {
                    key[y * columns + x] = map[x][y] != Color::EMPTY;
                }
            }
            if (!seen.insert(key).second) {
                continue;
            }

            const int32_t cleared = static_cast<int32_t>(
                after.getTotalLinesCleared() - linesBefore);
            int32_t totalHoles = 0, bumpiness = 0, totalHeight = 0,
                    maxHeight = 0;
            int32_t previousHeight = 0;
            for (int x = 0; x < columns; x++) {
                int32_t height = 0, filled = 0;
                for (int y = 0; y < rows; y++) {
                    if (key[y * columns + x]) {
                        if (height == 0) {
                            height = rows - y;
                        }
                        filled++;
                    }
                }
                // Cells below the top block are either filled or holes
                heights.push_back(height);
                holes.push_back(height - filled);
                totalHoles += height - filled;
                totalHeight += height;
                maxHeight = std::max(maxHeight, height);
                if (x > 0) {
                    bumpiness += std::abs(height - previousHeight);
                }
                previousHeight = height;
            }

            actions.push_back(rotation * columns + column);
            for (char cell : key) {
                boards.push_back(cell != 0);
            }
            lines.push_back(cleared);
            gameOver.push_back(after.getStatus() == Logic::Status::GAME_OVER);
            features.insert(
                features.end(),
                {static_cast<float>(cleared), static_cast<float>(totalHoles),
                 static_cast<float>(bumpiness), static_cast<float>(totalHeight),
                 static_cast<float>(maxHeight)});
            results.push_back(std::move(after));
        }
    }

    const auto n = static_cast<py::ssize_t>(actions.size());
    auto toArray = [](const auto &values, std::vector<py::ssize_t> shape) {
        using T = typename std::decay_t<decltype(values)>::value_type;
        py::array_t<T> array(shape);
        std::copy(values.begin(), values.end(), array.mutable_data());
        return array;
    };
    py::dict result;
    result["actions"] = toArray(actions, {n});
    result["boards"] = toArray(boards, {n, rows, columns});
    result["lines"] = toArray(lines, {n});
    result["game_over"] = toArray(gameOver, {n});
    result["heights"] = toArray(heights, {n, columns});
    result["holes"] = toArray(holes, {n, columns});
    result["features"] = toArray(features, {n, N_FEATURES});
    result["logics"] = py::cast(std::move(results));
    return result;
}

void bindTetris(py::module_ &m) {
    py::class_<Application>(m, "Tetris")
        .def(py::init([]() {
            const auto file = py::module_::import("tetris")
                                  .attr("__file__")
                                  .cast<std::string>();
            return std::make_unique<Application>(
                std::filesystem::path(file).parent_path());
        }))
        .def("start",
             [](Application &app) {
                 if (app.start()) {
                     throw std::runtime_error(
                         "Could not create the window or load OpenGL");
                 }
             })
        .def("step", &Application::step,
             "Runs one frame. Returns False once the window was closed.")
        .def("run_forever", &Application::runForever,
             py::call_guard<py::gil_scoped_release>())
        .def_property_readonly("logic", &Application::logic,
                               py::return_value_policy::reference_internal);
}

}  // namespace

PYBIND11_MODULE(tetris, m) {
    m.doc() = "Tetris game, logic and settings";

    bindTetromino(m);
    bindLogic(m);
    bindSettings(m);
    bindTetris(m);

    m.def("placements", &findPlacements, py::arg("logic"),
          "Every distinct hard drop of the active piece (rotation x column), "
          "simulated on copies. Returns a dict of numpy arrays (actions, "
          "boards, lines, game_over, heights, holes, features) and the "
          "resulting games (logics).");
}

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
#include <memory>
#include <stdexcept>
#include <string>

namespace py = pybind11;

namespace {

// Like ColorGrid, but only whether each cell is filled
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

// numpy array of shape (size_x, size_y, 4)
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

// numpy array of shape (size_x, size_y)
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

// The placed blocks plus the active tetromino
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

    // Tetrominoes and maps are copies: they don't change as the game goes on
    logic.def(py::init<>())
        .def("reset", &Logic::reset)
        .def("update", &Logic::update, py::arg("delta_time"))
        .def("input", &Logic::input, py::arg("action"))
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
        .def("update", &Settings::update, py::arg("hotkeys"))
        .def("hotkey", &Settings::hotkey, py::arg("action"))
        .def("action_name", &Settings::actionName, py::arg("action"))
        .def("record_score", &Settings::recordScore, py::arg("score"))
        .def("record_time", &Settings::recordTime, py::arg("time"))
        .def_property_readonly("hotkeys",
                               [](const Settings &settings) {
                                   return settings.hotkeys_;
                               })
        .def_property_readonly("default_hotkeys",
                               [](const Settings &settings) {
                                   return settings.defaultHotkeys_;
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

void bindTetris(py::module_ &m) {
    py::class_<Application>(m, "Tetris")
        // res/ and settings.json are looked up next to this module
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
}

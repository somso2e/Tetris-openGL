#include "core/TetrisLogic.hpp"
#include "graphics/Application.hpp"

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <Python.h>

namespace py = pybind11;

PYBIND11_MODULE(Tetris, m) {
    py::class_<core::TetrisLogic> game(m, "Tetris");
    game.def(py::init<>())
        .def("start", &core::TetrisLogic::start)
        .def("restart", &core::TetrisLogic::initMembers)
        .def("update",
             [](core::TetrisLogic &l) {
                 l.update(0.016);
             })
        .def("process_input", &core::TetrisLogic::processInput)
        .def_property_readonly("is_game_over", &core::TetrisLogic::isGameOver)
        .def_property_readonly("done", &core::TetrisLogic::isGameOver)
        .def_property_readonly("display_map",
                               [](const core::TetrisLogic &l) {
                                   return l.getBoolDisplayMap();
                               })
        .def_property_readonly("map",
                               [](const core::TetrisLogic &l) {
                                   return l.getBoolMap();
                               })
        .def_property_readonly("active_tetromino",
                               &core::TetrisLogic::getActiveTetromino)
        .def_property_readonly("score", &core::TetrisLogic::getScore)
        .def_property_readonly("total_lines_cleared",
                               &core::TetrisLogic::getTotalLinesCleared)
        .def_readwrite("seeded_mode", &core::TetrisLogic::seededMode)
        .def_readwrite("seed", &core::TetrisLogic::seed)
        .def_property_readonly("next_queue", &core::TetrisLogic::getNextQueue)
        .def_property_readonly("can_swap", &core::TetrisLogic::isFirstSwap)
        .def_property_readonly("held_tetromino_type",
                               &core::TetrisLogic::getHeldTetrominoType)
        .def_property(
            "debug_out",
            [](const core::TetrisLogic &) {
                return "";
            },
            [](core::TetrisLogic &, std::string) {});

    py::class_<core::Point> point(m, "point");
    point.def(py::init<>())
        .def_property(
            "x",
            [](const core::Point &p) {
                return p.x;
            },
            nullptr)
        .def_property(
            "y",
            [](const core::Point &p) {
                return p.y;
            },
            nullptr);

    py::class_<core::Tetromino> tetromino(m, "Tetromino");
    tetromino.def(py::init<>())
        .def_readonly("t", &core::Tetromino::type)
        .def_readonly("pos", &core::Tetromino::pos)
        .def_readonly("blocks", &core::Tetromino::blocks);

    py::enum_<core::TetrominoType>(m, "TetrominoType")
        .value("I", core::TetrominoType::I)
        .value("O", core::TetrominoType::O)
        .value("J", core::TetrominoType::J)
        .value("L", core::TetrominoType::L)
        .value("T", core::TetrominoType::T)
        .value("S", core::TetrominoType::S)
        .value("Z", core::TetrominoType::Z)
        .export_values();

    py::enum_<core::Movement>(game, "movement")
        .value("right", core::Movement::RIGHT)
        .value("left", core::Movement::LEFT)
        .value("down", core::Movement::DOWN)
        .value("rotateR", core::Movement::ROTATE_R)
        .value("rotateL", core::Movement::ROTATE_L)
        .value("rotate2", core::Movement::ROTATE2)
        .value("swap", core::Movement::SWAP)
        .value("hard_drop", core::Movement::HARD_DROP)
        .export_values();

    py::enum_<AppState>(m, "AppState")
        .value("MAIN_MENU", AppState::MAIN_MENU)
        .value("ACTIVE", AppState::ACTIVE)
        .value("PAUSE", AppState::PAUSE)
        .value("GAME_OVER", AppState::GAME_OVER)
        .value("YOU_WON", AppState::YOU_WON)
        .value("COUNT_DOWN", AppState::COUNT_DOWN)
        .export_values();

    py::class_<Application> app(m, "Application");
    app.def(py::init<>())
        .def("start", &Application::start)
        .def("run_forever", &Application::runForever)
        .def("update", &Application::update)
        .def("shutdown", &Application::shutdown)
        .def("is_running", &Application::isRunning)
        .def_readwrite("logic", &Application::logic)
        .def_readwrite("state", &Application::state);
}

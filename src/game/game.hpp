#pragma once

#include "engine/renderer.hpp"
#include "settings.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <random>

typedef glm::vec<2, int> Point;
class Game {
public:
    Game(Renderer *renderer);
    void Update();

    enum class GameState {
        MainMenu,
        GameModeMenu,
        Active,
        Pause,
        GameOver,
        YouWon,
        CountDown,
        HotkeyMenu,
        EditingHotkey,
        CatchedHotkey,
        About,
        HighScoreMenu,
    };
    enum class GameMode { Classic, FourtyLines };
    enum class Movement { Right, Left, Down, RotateR, RotateL, Rotate2 };

    enum class Color {
        Empty,
        White,
        Gray,
        Yellow,
        Green,
        Orange,
        Cyan,
        Magenta,
        Pink,
        Red,
        Blue,
        Gray1,
        Gray2,
        Gray3
    };
    enum TetrominoType { I, O, J, L, T, S, Z };

    struct Tetromino {
        std::array<Point, 4> blocks;
        Color color;
        enum TetrominoType type;
        Point pos;
        int rotation = 0;
        bool placed = false;
    };

    bool IsKeyPressed(int key);
    bool IsKeyHeld(int key, double repeatInterval = 0.033,
                   double repeatDelay = 0.150);
    void ProcessInput();
    std::string GetTime(double elapsedTime);

    template <std::size_t size_x, std::size_t size_y>
    void DrawGrid(std::array<std::array<Color, size_y>, size_x> &grid,
                  const glm::vec2 offset);
    void Render();
    void RenderScoreBox();
    void RenderPause();
    void RenderYouWon();
    void RenderGameOver();
    void RenderCountDown();

    void RenderHotkeysMenu();
    void DrawHighlightSelection(const glm::vec2 &position,
                                const glm::vec2 &size, const float &thickness,
                                const glm::vec4 &color);

    void RenderGameModeSelect();
    void RenderMainMenu();
    void RenderAbout();
    void RenderRecordsMenu();

    bool HasCollied(Tetromino tetromino);
    Tetromino GenerateTetromino();
    bool MoveTetromino(Tetromino &tetromino, Movement movement);
    void SwapTetromino();

    void Restart();

    void UpdateHighScore();
    static glm::vec4 GetColor(Color color);
    const char *GetKeyName(int key);

private:
    // Sizes and compenents locations
    static const unsigned int NUM_OF_CELLS_W = 10;
    static const unsigned int NUM_OF_CELLS_H = 20;
    static const unsigned int NEXT_TETROMINOES_COUNT = 5;
    static const auto MAX_VISIBLE_SETTINGS_ = 12;

    static constexpr float CellSize_ = (float)windowHeight / NUM_OF_CELLS_H;

    static const glm::vec2 MainMapCoords_;
    static const glm::vec2 HeldPieceCoords_;
    static const glm::vec2 ScoreWindowCoords_;
    static const glm::vec2 NextPieceCoords_;
    static const float PauseButtonSize_;
    static const glm::vec2 PauseButtonCoords_;

    static const glm::vec2 SettingsBoxSize_;
    static const glm::vec2 SettingsBoxCoords_;

    static constexpr float DefaultFontSize_ = windowHeight / 20.0f;

    // Textures
    GLuint EmptyCellTextureID_;
    GLuint GridTextureID_;
    GLuint PauseButtonTextureID_;
    GLuint ArrowUpTextureID_;
    GLuint ArrowDownTextureID_;

    static const std::vector<Tetromino> TETROMINOES;

    //Maps
    std::array<std::array<Color, NUM_OF_CELLS_H>, NUM_OF_CELLS_W> Map_;
    std::array<std::array<Color, NUM_OF_CELLS_H>, NUM_OF_CELLS_W> DisplayMap_;
    std::array<std::array<Color, NEXT_TETROMINOES_COUNT * 3>, 4> NextPiecesMap_;
    std::array<std::array<Color, 4>, 4> HeldPieceMap_;

    typedef std::array<std::array<bool, NUM_OF_CELLS_H>, NUM_OF_CELLS_W>
        bool_map;
    bool_map BoolDisplayMap_, PreviousBoolDisplayMap_;

    void SaveToMemoryReplay(bool_map state, bool_map previousState,
                            uint32_t done, uint32_t action);
    void FlushMemoryBuffer();
    struct buffer {
        bool_map state, nextState;
        uint32_t done;
        uint32_t action;
        uint32_t score;
        uint32_t lines;
    };
    std::vector<buffer> Buffer_;
    static const int MAX_BUFFER_SIZE = 1000;

    GameState State_, PreviousState_;
    GameMode GameMode_;
    uint8_t Keys_[350];
    bool KeysProcessed_[350];

    Text *SmallText_;
    Text *BigText_;

    Tetromino ActiveTetromino_;
    Tetromino PreviousTetromino_;
    std::array<Tetromino, NEXT_TETROMINOES_COUNT> NextQueue_{};

    std::array<int, 7> GeneratedBag_;
    unsigned int BagIndex_;

    bool CanSwap_, FirstSwap_;
    TetrominoType HeldTetrominoType_;

    // Timers
    double FallTimer_;
    double LockDownTimer_;
    double FallSpeed_{};
    const double LOCK_DOWN_TIMEOUT = 0.5;

    double ElapsedTime_;

    uint32_t Score_;
    uint32_t Level_;
    uint32_t TotalLinesCleared_;

    unsigned int CountDownInd_;
    double CountDownTimer_;

    int HighlightedSettingsInd_;
    int InputCustomHotkey_;
    int TopModuleind_;
    bool InvalidCustomHotkey_;
    bool MenuHighlighted_;
    std::vector<Settings::Module> DisplayHotkeys_;

    void InitMembers();

    std::array<double, 350> KeysRepeatTimer_{};

    Renderer *Renderer_;
};

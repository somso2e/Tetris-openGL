#include "AboutScreen.hpp"

#include "engine/utils/utils.hpp"
#include "ScreenManager.hpp"

using AppState = ScreenManager::AppState;

AboutScreen::AboutScreen(ScreenManager &screenManager)
    : Screen(screenManager)
    , mainBody_(engine::Label(screenManager_.smallText()))
    , backBtn_(engine::LabeledBox(screenManager_.smallText())) {
    mainBody_
        .setText("Tetris  clone  made  using  OpenGL  in  C++\n"
                 "Developed  by  Somso2e  in  the  spring  of  2022  as  a  "
                 "passion  project.\n"
                 "The  full  source  code  is  available  at\n"
                 "https://github.com/somso2e/Tetris-openGL")
        .setPosition(engine::relative(0.5f, 0.25f))
        .setSize(DEFAULT_FONT_SIZE / 1.2f);

    static const auto pos = engine::relative(0.5f, 0.75f);
    static const auto size = engine::relative(1.0f / 3, 1.0f / 9);
    backBtn_.setText("BACK")
        .anchorCenter()
        .setPosition(pos)
        .setSize(size)
        .setColor(Color::GRAY1)
        .setTextSize(DEFAULT_FONT_SIZE)
        .setBorderColor(Color::GRAY3)
        .setBorderThickness(5.0f)
        .setPadding(5.0f);
}

void AboutScreen::update() {
}

void AboutScreen::render() {
    mainBody_.draw();
    backBtn_.draw();
}

void AboutScreen::processInput() {
    if (screenManager_.userInput().isKeyPressed(GLFW_KEY_ENTER)) {
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

#include "AboutScreen.hpp"

#include "engine/core/UserInput.hpp"
#include "engine/utils/utils.hpp"
#include "Layout.hpp"
#include "ScreenManager.hpp"

using AppState = ScreenManager::AppState;

AboutScreen::AboutScreen(ScreenManager &screenManager)
    : AbstractScreen(screenManager) {
    mainBody_.setFont(&screenManager_.smallFont())
        .setText("Tetris  clone  made  using  OpenGL  in  C++\n"
                 "Developed  by  Somso2e  in  the  spring  of  2022  as  a  "
                 "passion  project.\n"
                 "The  full  source  code  is  available  at\n"
                 "https://github.com/somso2e/Tetris-openGL")
        .setPosition(engine::relative(0.5f, 0.25f))
        .setSize(layout::FONT_SIZE / 1.2f);

    backBtn_.setText("BACK")
        .setFont(&screenManager_.smallFont())
        .anchorCenter()
        .setPosition(engine::relative(0.5f, 0.75f))
        .setSize(layout::BUTTON_SIZE)
        .setColor(Color::GRAY1)
        .setTextSize(layout::FONT_SIZE)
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
    if (engine::userInput().isKeyPressed(GLFW_KEY_ENTER)) {
        screenManager_.setState(AppState::MAIN_MENU);
    }
}

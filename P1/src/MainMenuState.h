#pragma once

#include "gameState.h"

class MainMenuState : public GameState
{
private:
    static constexpr float BUTTON_X = 270.0f;
    static constexpr float BUTTON_WIDTH = 260.0f;
    static constexpr float BUTTON_HEIGHT = 60.0f;
    static constexpr float NEW_GAME_Y = 240.0f;
    static constexpr float EXIT_Y = 400.0f;

public:
    MainMenuState(Game* game); // prepara el fondo y los botones del menú
};

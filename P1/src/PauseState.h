#pragma once

#include "gameState.h"

class PauseState : public GameState
{
private:
    static constexpr float BUTTON_X = 270.0f;
    static constexpr float BUTTON_WIDTH = 260.0f;
    static constexpr float BUTTON_HEIGHT = 60.0f;
    static constexpr float CONTINUE_Y = 180.0f;
    static constexpr float RETURN_MENU_Y = 420.0f;

public:
    PauseState(Game* game); // prepara los botones de la pausa

    void handleEvent(const SDL_Event& event) override; // permite continuar con esc
};

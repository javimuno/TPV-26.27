#include "PauseState.h"

#include "game.h"
#include "Label.h"
#include "Button.h"

PauseState::PauseState(Game* game)
    : GameState(game)
{
    addObject(new Label(this,
        Rectangle({ 0.0f, 0.0f }, Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT),
        game->getTexture(Game::MENU_BACKGROUND)));

    Button* continueButton = new Button(this,
        Rectangle({ BUTTON_X, CONTINUE_Y }, BUTTON_WIDTH, BUTTON_HEIGHT),
        game->getTexture(Game::CONTINUE_TEXT));

    addObject(continueButton);
    addEventListener(continueButton);
    continueButton->connect([this]() {
        // retiramos la pausa y recuperamos la partida
        getGame()->popState();
        });

    Button* menuButton = new Button(this,
        Rectangle({ BUTTON_X, RETURN_MENU_Y }, BUTTON_WIDTH, BUTTON_HEIGHT),
        game->getTexture(Game::RETURN_MENU_TEXT));

    addObject(menuButton);
    addEventListener(menuButton);
    menuButton->connect([this]() {
        // retiramos la pausa y después la partida
        getGame()->popState();
        getGame()->popState();
        });
}

void PauseState::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_KEY_DOWN
        && event.key.key == SDLK_ESCAPE
        && !event.key.repeat) {

        getGame()->popState();
        return;
    }

    GameState::handleEvent(event);
}

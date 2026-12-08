#include "MainMenuState.h"

#include "game.h"
#include "Label.h"
#include "Button.h"
#include "PlayState.h"

MainMenuState::MainMenuState(Game* game)
    : GameState(game)
{
    addObject(new Label(this,
        Rectangle({ 0.0f, 0.0f }, Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT),
        game->getTexture(Game::MENU_BACKGROUND)));

    Button* newGame = new Button(this,
        Rectangle({ BUTTON_X, NEW_GAME_Y }, BUTTON_WIDTH, BUTTON_HEIGHT),
        game->getTexture(Game::NEW_GAME_TEXT));

    addObject(newGame);
    addEventListener(newGame);
    newGame->connect([this]() {
        // mantenemos el menú debajo de la partida
        getGame()->pushState(new PlayState(getGame()));
        });

    Button* exitButton = new Button(this,
        Rectangle({ BUTTON_X, EXIT_Y }, BUTTON_WIDTH, BUTTON_HEIGHT),
        game->getTexture(Game::EXIT_TEXT));

    addObject(exitButton);
    addEventListener(exitButton);
    exitButton->connect([this]() {
        // retirar el único estado deja terminar la aplicación
        getGame()->popState();
        });
}

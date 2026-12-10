#include "PauseState.h"

#include <exception>
#include <string>

#include "game.h"
#include "texture.h"
#include "fileDialog.h"
#include "MainMenuState.h"
#include "PlayState.h"

PauseState::PauseState(Game* game, PlayState* playState)
    : GameState(game),
    playState(playState),
    fileDialog(new FileDialog(this))
{
    fileDialog->addFilter(
        PlayState::SAVE_FILTER_NAME,
        PlayState::SAVE_FILTER_PATTERN
    );
    addObject(fileDialog);

    float y = FIRST_BUTTON_Y;

    Texture* continueTexture = game->getTexture(Game::CONTINUAR);
    addButton(continueTexture, y, [this]() {
        getGame()->popState();
        });
    y += continueTexture->getFrameHeight() + BUTTON_GAP;

    Texture* saveTexture = game->getTexture(Game::GUARDAR_PARTIDA);
    addButton(saveTexture, y, [this]() { saveGame(); });
    y += saveTexture->getFrameHeight() + BUTTON_GAP;

    Texture* loadTexture = game->getTexture(Game::CARGAR_PARTIDA);
    addButton(loadTexture, y, [this]() { loadGame(); });
    y += loadTexture->getFrameHeight() + BUTTON_GAP;

    addButton(game->getTexture(Game::VOLVER_AL_MENU), y, [this]() {
        backToMainMenu();
        });

    y += loadTexture->getFrameHeight() + BUTTON_GAP;

    addButton(game->getTexture(Game::SALIR), y, [this]() {
        getGame()->quit();
        });
}

void PauseState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    // La partida sigue en la pila debajo, congelada
    playState->renderScene();

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, OVERLAY_ALPHA);

    const SDL_FRect window{
        0.0f, 0.0f,
        static_cast<float>(Game::WINDOW_WIDTH),
        static_cast<float>(Game::WINDOW_HEIGHT)
    };
    SDL_RenderFillRect(renderer, &window);

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    GameState::render();   // botones

    SDL_RenderPresent(renderer);
}


// Pide un archivo y guarda en el la partida. Los errores se muestran en un
// cuadro de mensaje y la partida sigue en pausa.
void PauseState::saveGame()
{
    fileDialog->saveFile([this](std::string filename) {
        try
        {
            playState->saveGame(filename);
        }
        catch (const std::exception& e)
        {
            getGame()->showError(e.what());
        }
        });
}

// Pide un archivo y carga la partida. Si es correcta, se reanuda el juego;
// si no, se muestra el error y se sigue en pausa con la partida intacta.
void PauseState::loadGame()
{
    fileDialog->openFile([this](std::string filename) {
        try
        {
            playState->loadGame(filename);
            getGame()->popState();
        }
        catch (const std::exception& e)
        {
            getGame()->showError(e.what());
        }
        });
}

// Desapila la pausa y sustituye la partida (el estado de debajo) por el menu.
void PauseState::backToMainMenu()
{
    Game* game = getGame();

    game->popState();
    game->replaceState(new MainMenuState(game));
}

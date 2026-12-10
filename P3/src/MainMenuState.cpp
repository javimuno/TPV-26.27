#include "MainMenuState.h"

#include <exception>
#include <memory>

#include "game.h"
#include "texture.h"
#include "fileDialog.h"
#include "PlayState.h"
#include "Label.h"

MainMenuState::MainMenuState(Game* game)
    : GameState(game),
    fileDialog(new FileDialog(this))
{
    addBackground(game->getTexture(Game::FONDO_MENU));

    fileDialog->addFilter(
        PlayState::SAVE_FILTER_NAME,
        PlayState::SAVE_FILTER_PATTERN
    );
    addObject(fileDialog);

    float y = FIRST_BUTTON_Y;

    Texture* newGameTexture = game->getTexture(Game::NUEVA_PARTIDA);
    addButton(newGameTexture, y, [this]() {
        getGame()->replaceState(new PlayState(getGame()));
        });
    y += newGameTexture->getFrameHeight() + BUTTON_GAP;

    Texture* loadTexture = game->getTexture(Game::CARGAR_PARTIDA);
    addButton(loadTexture, y, [this]() {
        fileDialog->openFile([this](std::string filename) {
            loadGame(filename);
            });
        });
    y += loadTexture->getFrameHeight() + BUTTON_GAP;

    addButton(game->getTexture(Game::SALIR), y, [this]() {
        getGame()->quit();
        });
}

void MainMenuState::loadGame(const std::string& filename)
{
    try
    {
        auto playState = std::make_shared<PlayState>(getGame());
        playState->loadGame(filename);
        getGame()->replaceState(playState);
    }
    catch (const std::exception& e)
    {
        getGame()->showError(e.what());
    }
}

void MainMenuState::addBackground(Texture* texture)
{
    addObject(new Label(
        this,
        texture,
        0.0f,
        0.0f,
        static_cast<float>(Game::WINDOW_WIDTH),
        static_cast<float>(Game::WINDOW_HEIGHT)
    ));
}

void MainMenuState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    // Dibujar imagen de fondo y resto de objetos
    GameState::render();

    // Mostrar el resultado
    SDL_RenderPresent(renderer);
}

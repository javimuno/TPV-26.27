
#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <array>

#include "gameStateMachine.h"

class Texture;

class Game : private GameStateMachine
{
public:
    static constexpr int FRAME_RATE = 30;
    static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;

    static constexpr int WINDOW_WIDTH = 800;
    static constexpr int WINDOW_HEIGHT = 600;

    static constexpr float GAME_SCALE = 0.25f;
    static constexpr float BUTTERFLY_SCALE = 0.5f;



    enum TextureName
    {
        BOW = 0,
        ARROW,
        BALLOON,
        BUTTERFLY,
        DIGITS,
        SALIR,
        NUEVA_PARTIDA,
        CONTINUAR,
        GUARDAR_PARTIDA,
        CARGAR_PARTIDA,
        FONDO_MENU,
        NIVEL,
        PUNTUACION,
        VOLVER_AL_MENU,
        REWARDS,
        NUM_TEXTURES
    };

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    std::array<Texture*, NUM_TEXTURES> textures{};

    bool exit = false;

    void handleEvents();

public:
    Game();
    ~Game();

    using GameStateMachine::pushState;
    using GameStateMachine::popState;
    using GameStateMachine::replaceState;

    Texture* getTexture(TextureName name) const;

    SDL_Renderer* getRenderer() const;
    SDL_Window* getWindow() const;

    // Muestra un cuadro de mensaje del sistema con un error recuperable
    // (por ejemplo, un archivo de partida incorrecto) sin cerrar el juego.
    void showError(const char* message) const;

    void run();

    // Termina la aplicacion al acabar el fotograma en curso
    void quit();
};

inline Texture* Game::getTexture(TextureName name) const
{
    return textures[name];
}

inline SDL_Renderer* Game::getRenderer() const
{
    return renderer;
}

inline void Game::quit()
{
    exit = true;
}

inline SDL_Window* Game::getWindow() const
{
    return window;
}

#endif

#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <array>

#include "gameStateMachine.h"

class Texture;

class Game : private GameStateMachine
{
public:
    // actualizaciones por segundo y tiempo entre ellas
    static constexpr int FRAME_RATE = 30;
    static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;

    // tamaño de la ventana
    static constexpr int WINDOW_WIDTH = 800;
    static constexpr int WINDOW_HEIGHT = 600;

    enum TextureName
    {
        BOW = 0,
        ARROW,
        BALLOON,
        BUTTERFLY,
        MENU_BACKGROUND,
        NEW_GAME_TEXT,
        LOAD_GAME_TEXT,
        CONTINUE_TEXT,
        SAVE_GAME_TEXT,
        RETURN_MENU_TEXT,
        EXIT_TEXT,
        LEVEL_TEXT,
        SCORE_TEXT,
        NUM_TEXTURES
    };

    // permiten cambiar de estado a través de game
    using GameStateMachine::pushState;
    using GameStateMachine::popState;
    using GameStateMachine::replaceState;

    Game();  // prepara los recursos y el primer estado
    ~Game(); // libera los estados y los recursos

    Texture* getTexture(TextureName name) const; // devuelve la textura solicitada
    SDL_Renderer* getRenderer() const; // permite dibujar con el renderer del juego

    void run(); // ejecuta el bucle principal

private:
    static constexpr const char* WINDOW_TITLE = "Bow & Arrow 3.0";
    static constexpr const char* IMAGE_ROOT = "../assets/images/";

    SDL_Window* window;
    SDL_Renderer* renderer;
    std::array<Texture*, NUM_TEXTURES> textures;
    bool exit;

    void handleEvents(); // recoge los eventos y los pasa al estado actual
    void render() const; // dibuja el estado actual y muestra el resultado
    void loadTextures(); // carga las imágenes del juego
    void releaseResources(); // libera los estados y después sus recursos
};

inline Texture* Game::getTexture(TextureName name) const
{
    return textures[name];
}

inline SDL_Renderer* Game::getRenderer() const
{
    return renderer;
}

#endif

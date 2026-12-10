
#include "game.h"

#include <string>
#include <array>

#include <SDL3_image/SDL_image.h>

#include "texture.h"
#include "PlayState.h"
#include "MainMenuState.h"

#include "SDLError.h"

using namespace std;

// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";

// Estructura para especificar las texturas que hay que cargar
// y el tamaño de su matriz de frames.
struct TextureSpec
{
    const char* name;
    int nrows = 1;
    int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
    TextureSpec{"bow.png", 1, 2},
    {"arrow.png"},
    {"balloons.png", 7, 6},
    {"butterfly.png", 4, 10},
    {"digits.png", 1, 10},
    {"salir.png"},
    {"nuevaPartida.png"},
    {"continuar.png"},
    {"guardarPartida.png"},
    {"cargarPartida.png"},
    {"menuBackground.png"},
    {"nivel.png"},
    {"puntuacion.png"},
    {"volverAlMenu.png"},
    {"rewards.png", 10, 8},
};

Game::Game()
{
    textures.fill(nullptr);

    try {
        // Inicializar SDL
        if (!SDL_Init(SDL_INIT_VIDEO))
            throw SDLError("Error al inicializar SDL");

        // Crear ventana y renderer
        if (!SDL_CreateWindowAndRenderer(
            WINDOW_TITLE,
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            0,
            &window,
            &renderer))
        {
            throw SDLError("Error al crear la ventana o el renderer");
        }

        // Cargar texturas
        string imgRoot = IMAGE_ROOT;

        for (size_t i = 0; i < textures.size(); i++) {
            auto [name, nrows, ncols] = textureList[i];

            try {
                textures[i] = new Texture(
                    renderer,
                    (imgRoot + name).c_str(),
                    nrows,
                    ncols
                );
            }
            catch (const SDLError& error) {
                throw SDLError(
                    "Error al cargar la imagen "s + name
                    + ": " + error.what()
                );
            }
        }

        // Crear el primer estado del juego
        pushState(new MainMenuState(this));
    }
    catch (...) {
        // Liberar las texturas que se hayan creado
        for (Texture*& texture : textures) {
            delete texture;
            texture = nullptr;
        }

        // Liberar recursos SDL
        if (renderer != nullptr) {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }

        if (window != nullptr) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        SDL_Quit();

        throw;
    }
}

Game::~Game()
{
    // Destruir primero los estados y sus objetos
    while (!empty()) {
        popState();
    }

    // Liberar texturas
    for (Texture*& texture : textures) {
        delete texture;
        texture = nullptr;
    }

    // Liberar SDL
    if (renderer != nullptr)
        SDL_DestroyRenderer(renderer);

    if (window != nullptr)
        SDL_DestroyWindow(window);

    SDL_Quit();
}

void Game::showError(const char* message) const
{
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_ERROR,
        "Error",
        message,
        window
    );
}

void Game::run()
{
    while (!exit && !empty()) {

        Uint32 frameStart = SDL_GetTicks();

        handleEvents();

        if (!exit && !empty()) {
            update(FRAME_PERIOD / 1000.0f);
            render();
        }

        Uint32 frameTime = SDL_GetTicks() - frameStart;

        if (frameTime < FRAME_PERIOD)
            SDL_Delay(FRAME_PERIOD - frameTime);
    }
}

/*void Game::handleEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_EVENT_QUIT) {
            exit = true;
        }
        else if (event.type == SDL_EVENT_KEY_DOWN &&
            event.key.key == SDLK_ESCAPE) {
            exit = true;
        }
        else {
            // Enviar el evento al estado actual
            GameStateMachine::handleEvent(event);
        }
    }

    
}*/

void Game::handleEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_EVENT_QUIT) {
            exit = true;
        }
        else {
            GameStateMachine::handleEvent(event);
        }
    }
}

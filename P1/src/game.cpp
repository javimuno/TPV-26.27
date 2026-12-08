#include "game.h"

#include "PlayState.h"
#include "texture.h"
#include "GameError.h"
#include "MainMenuState.h"

#include <string>

// conserva la información de las texturas que usábamos en la plantilla
struct TextureSpec
{
    const char* name;
    int nrows = 1;
    int ncols = 1;
};

Game::Game()
    : window(nullptr),
    renderer(nullptr),
    textures{},
    exit(false)
{
    try {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            throw SDLError("SDL_Init");
        }

        if (!SDL_CreateWindowAndRenderer(
            WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT,
            0, &window, &renderer)) {
            throw SDLError("SDL_CreateWindowAndRenderer");
        }

        loadTextures();

        // el programa comienza en el menú principal
        pushState(new MainMenuState(this));
    }
    catch (...) {
        // si falla el arranque, liberamos lo que haya llegado a crearse
        releaseResources();
        throw;
    }
}

Game::~Game()
{
    releaseResources();
}

void Game::loadTextures()
{
    constexpr std::array<TextureSpec, NUM_TEXTURES> textureList{
    TextureSpec{ "bow.png", 1, 2 },
    { "arrow.png" },
    { "balloons.png", 7, 6 },
    { "butterfly.png", 4, 10 },
    { "menuBackground.png" },
    { "texts/nuevaPartida.png" },
    { "texts/cargarPartida.png" },
    { "texts/continuar.png" },
    { "texts/guardarPartida.png" },
    { "texts/volverAlMenu.png" },
    { "texts/salir.png" },
    { "texts/nivel.png" },
    { "texts/puntuacion.png" }
    };

    const std::string imageRoot = IMAGE_ROOT;

    for (size_t i = 0; i < textures.size(); ++i) {
        auto [name, nrows, ncols] = textureList[i];

        textures[i] = new Texture(
            renderer, (imageRoot + name).c_str(), nrows, ncols);
    }
}

void Game::releaseResources()
{
    // los objetos deben desaparecer antes que las texturas que utilizan
    while (!empty()) {
        popState();
    }

    for (Texture* texture : textures) {
        delete texture;
    }

    if (renderer != nullptr) {
        SDL_DestroyRenderer(renderer);
    }

    if (window != nullptr) {
        SDL_DestroyWindow(window);
    }

    SDL_Quit();
}

void Game::run()
{
    while (!exit && !empty()) {
        const Uint64 startTime = SDL_GetTicks();

        handleEvents();

        // un evento puede cerrar el programa o retirar el último estado
        if (exit || empty()) {
            break;
        }

        GameStateMachine::update(FRAME_PERIOD / 1000.0f);
        render();

        const Uint64 frameTime = SDL_GetTicks() - startTime;

        // esperamos solo el tiempo que falta para completar la vuelta
        if (frameTime < FRAME_PERIOD) {
            SDL_Delay(FRAME_PERIOD - frameTime);
        }
    }
}

void Game::handleEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            exit = true;
            return;
        }

        // el estado actual decide quién recibe cada evento
        GameStateMachine::handleEvent(event);
    }
}

void Game::render() const
{
    // el estado dibuja su contenido y game presenta el resultado
    GameStateMachine::render();
    SDL_RenderPresent(renderer);
}

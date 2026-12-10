
#pragma once

#include <list>
#include <SDL3/SDL.h>
#include <functional>
#include "EventHandler.h"

class Game;
class GameObject;
class Button;
class Texture;

class GameState
{
private:
    Game* game;

    SDL_Color backgroundColor{ 0, 0, 0, 255 };

    // Objetos que pertenecen a este estado
    std::list<GameObject*> gameObjects;

    // Objetos que reciben eventos de SDL
    std::list<EventHandler*> eventHandlers;

public:
    GameState(Game* game);
    virtual ~GameState();

    virtual void update(float delta);
    virtual void render() const;
    virtual void handleEvent(const SDL_Event& event);

    void addObject(GameObject* obj);
    void addEventListener(EventHandler* handler);
    void removeEventListener(EventHandler* handler);

    Game* getGame() const;

    // Gestión del color de fondo
    void setBackgroundColor(Uint8 r, Uint8 g, Uint8 b);
    SDL_Color getBackgroundColor() const;
    void renderBackground() const;

protected:
    // Elimina y destruye un objeto del estado en O(1) usando su iterador.
    void removeObject(GameObject* obj);

    // Crea un boton centrado horizontalmente en la ventana, a la altura
    // indicada, que ejecuta onClick al pulsarlo. Lo registra como objeto y
    // como oyente de eventos del estado, que se encarga de destruirlo.
    Button* addButton(Texture* texture, float y,
        std::function<void()> onClick);
};

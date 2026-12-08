#pragma once

#include <list>

#include "GameObject.h"
#include "EventHandler.h"

class Game;

// base común de la partida y los menús
class GameState
{
private:
    Game* game; // para acceder a los recursos del juego

    std::list<GameObject*> gameObjects; // objetos del estado
    std::list<EventHandler*> eventHandlers; // objetos que reciben eventos

protected:
    void clearObjects(); // borra los objetos y vacia listas

public:
    GameState(Game* game);
    virtual ~GameState(); // borra los objetos que queden al destruir el estado

    virtual void update(float delta); // actualiza los objetos y borra los que terminan
    virtual void render() const; // dibuja los objetos del estado
    virtual void handleEvent(const SDL_Event& event); // pasa el evento a los objetos registrados

    Game* getGame() const; // permite acceder al Game del estado

    void addObject(GameObject* object); // añade un objeto a este estado
    void addEventListener(EventHandler* handler); // registra un objeto que recibe eventos
};

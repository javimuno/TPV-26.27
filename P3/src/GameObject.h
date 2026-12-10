#pragma once

#include <list>

class GameState;

class GameObject {
public:
    // Posicion de este objeto en la lista gameObjects de su GameState.
    using ListIterator = std::list<GameObject*>::iterator;

    virtual ~GameObject() = default;

    virtual bool update(float dt) = 0;
    virtual void render() const = 0;

    // Lo llama el GameState justo antes de destruir el objeto mientras
    // el estado sigue vivo (no durante la destruccion del propio estado).
    // Permite al objeto darse de baja de otras estructuras del estado.
    virtual void onRemoved() {}

    // Iterador a la posicion del objeto en la lista del GameState.
    // Lo fija GameState::addObject y permite borrarlo en O(1).
    void setListIterator(ListIterator it) { listIterator = it; }
    ListIterator getListIterator() const { return listIterator; }

protected:
    GameState* game;

    GameObject(GameState* game) : game(game) {}

private:
    ListIterator listIterator;
};

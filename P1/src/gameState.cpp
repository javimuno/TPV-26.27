#include "gameState.h"

GameState::GameState(Game* game)
    : game(game)
{}

GameState::~GameState()
{
    clearObjects();
}

Game* GameState::getGame() const
{
    return game;
}

void GameState::addObject(GameObject* object)
{
    gameObjects.push_back(object);
}

void GameState::addEventListener(EventHandler* handler)
{
    eventHandlers.push_back(handler);
}

void GameState::clearObjects()
{
    // quitamos el registro de los objetos que recibían eventos
    eventHandlers.clear();

    // borramos los objetos que pertenecen al estado
    for (GameObject* object : gameObjects) {
        delete object;
    }

    gameObjects.clear();
}

void GameState::update(float delta)
{
    auto it = gameObjects.begin();

    while (it != gameObjects.end()) {
        if (!(*it)->update(delta)) {
            // si termina el objecto se elimina y borra
            delete* it;
            it = gameObjects.erase(it);
        }
        else {
            ++it;
        }
    }
}

void GameState::render() const
{
    for (const GameObject* object : gameObjects) {
        object->render();
    }
}

void GameState::handleEvent(const SDL_Event& event)
{
    for (EventHandler* handler : eventHandlers) {
        handler->handleEvent(event);
    }
}

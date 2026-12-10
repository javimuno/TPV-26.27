
#include "GameState.h"
#include "GameObject.h"
#include <iterator>
#include "game.h"
#include "Button.h"

GameState::GameState(Game* game)
    : game(game)
{
}

GameState::~GameState()
{
    // GameState es responsable de destruir sus objetos
    for (GameObject* obj : gameObjects)
        delete obj;

    gameObjects.clear();
    eventHandlers.clear();
}

void GameState::update(float delta)
{
    auto it = gameObjects.begin();

    while (it != gameObjects.end())
    {
        GameObject* obj = *it;

        if (!obj->update(delta))
        {
            obj->onRemoved();
            delete obj;
            it = gameObjects.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void GameState::render() const
{
    for (GameObject* obj : gameObjects)
        obj->render();
}

void GameState::handleEvent(const SDL_Event& event)
{
    for (EventHandler* handler : eventHandlers)
        handler->handleEvent(event);
}

void GameState::addObject(GameObject* obj)
{
    if (obj)
    {
        gameObjects.push_back(obj);
        obj->setListIterator(std::prev(gameObjects.end()));
    }
}

void GameState::addEventListener(EventHandler* handler)
{
    if (handler)
        eventHandlers.push_back(handler);
}

void GameState::removeEventListener(EventHandler* handler)
{
    eventHandlers.remove(handler);
}

Game* GameState::getGame() const
{
    return game;
}

void GameState::removeObject(GameObject* obj)
{
    if (!obj)
        return;

    obj->onRemoved();
    gameObjects.erase(obj->getListIterator());
    delete obj;
}


void GameState::setBackgroundColor(Uint8 r, Uint8 g, Uint8 b)
{
    backgroundColor = { r, g, b, 255 };
}

SDL_Color GameState::getBackgroundColor() const
{
    return backgroundColor;
}

void GameState::renderBackground() const
{
    SDL_Renderer* renderer = game->getRenderer();

    SDL_SetRenderDrawColor(
        renderer,
        backgroundColor.r,
        backgroundColor.g,
        backgroundColor.b,
        backgroundColor.a
    );

    SDL_RenderClear(renderer);
}

Button* GameState::addButton(Texture* texture, float y,
    std::function<void()> onClick)
{
    const float x = (Game::WINDOW_WIDTH - texture->getFrameWidth()) / 2.0f;

    Button* button = new Button(this, texture, x, y);
    button->connect(std::move(onClick));

    addObject(button);
    addEventListener(button);

    return button;
}

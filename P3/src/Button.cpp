#include "Button.h"

Button::Button(GameState* game, Texture* texture, float x, float y, float scale)
    : Label(game, texture, x, y, scale)
{
}

void Button::connect(Callback callback)
{
    this->callback = callback;
}

bool Button::contains(float x, float y) const
{
    return x >= destRect.x &&
        x <= destRect.x + destRect.w &&
        y >= destRect.y &&
        y <= destRect.y + destRect.h;
}

void Button::handleEvent(const SDL_Event& event)
{
    switch (event.type)
    {
    case SDL_EVENT_MOUSE_MOTION:
        hovered = contains(event.motion.x, event.motion.y);
        break;

    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (event.button.button == SDL_BUTTON_LEFT &&
            contains(event.button.x, event.button.y))
        {
            if (callback)
                callback();
        }
        break;
    }
}

void Button::render() const
{
    if (hovered)
    {
        texture->render(destRect, SDL_Color{ 200, 200, 200, 255 });
    }
    else
    {
        Label::render();
    }
}

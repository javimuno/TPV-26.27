#include "Button.h"

#include "gameState.h"
#include "game.h"

Button::Button(GameState* state, const Rectangle& rect, Texture* texture)
    : Label(state, rect, texture), callback(), hovered(false)
{}

void Button::connect(Callback action)
{
    callback = action;
}

bool Button::containsPoint(float x, float y) const
{
    const Rectangle& rect = getRect();
    const float left = rect.getTopLeftCorner().getX();
    const float top = rect.getTopLeftCorner().getY();

    return x >= left && x < left + rect.getWidth()
        && y >= top && y < top + rect.getHeight();
}

bool Button::update(float)
{
    float mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    hovered = containsPoint(mouseX, mouseY);
    return true;
}

void Button::render() const
{
    Label::render();

    if (hovered) {
        SDL_Renderer* renderer = getState()->getGame()->getRenderer();
        SDL_FRect border = getRect().to_sdl();

        // marcamos el borde cuando el ratón está sobre el botón
        SDL_SetRenderDrawColor(renderer,
            HOVER_COLOR.r, HOVER_COLOR.g,
            HOVER_COLOR.b, HOVER_COLOR.a);

        SDL_RenderRect(renderer, &border);
    }
}

void Button::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN
        && event.button.button == SDL_BUTTON_LEFT
        && containsPoint(event.button.x, event.button.y)
        && callback) {

        callback();
    }
}

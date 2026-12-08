#pragma once

#include <functional>

#include "Label.h"
#include "EventHandler.h"

class Button : public Label, public EventHandler
{
public:
    using Callback = std::function<void()>;

    Button(GameState* state, const Rectangle& rect, Texture* texture);

    void connect(Callback action); // guarda la acción que ejecutará el botón
    void render() const override; // dibuja el botón y su resaltado
    bool update(float delta) override; // comprueba si el ratón está encima
    void handleEvent(const SDL_Event& event) override; // ejecuta la acción al pulsarlo

private:
    static constexpr SDL_Color HOVER_COLOR{ 255, 180, 0, 255 };

    Callback callback;
    bool hovered;

    bool containsPoint(float x, float y) const; // comprueba si el punto está dentro
};

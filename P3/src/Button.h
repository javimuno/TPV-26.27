#pragma once

#include <functional>

#include "Label.h"
#include "EventHandler.h"

class Button : public Label, public EventHandler
{
public:
    using Callback = std::function<void()>;

private:
    Callback callback;
    bool hovered = false;

    bool contains(float x, float y) const;

public:
    Button(GameState* game, Texture* texture, float x, float y, float scale = 1.0f);

    void connect(Callback callback);

    void handleEvent(const SDL_Event& event) override;
    void render() const override;
};

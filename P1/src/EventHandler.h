#pragma once

#include <SDL3/SDL_events.h>

/*Recibe un evento SDL*/
class EventHandler
{
public:
    virtual ~EventHandler() = default;

    virtual void handleEvent(const SDL_Event& event) = 0;
};

#pragma once

#include "GameObject.h"
#include "texture.h"

class Label : public GameObject
{
protected:
    Texture* texture;
    SDL_FRect destRect;

public:
    // Etiqueta con el tamano de la textura multiplicado por scale
    Label(GameState* game, Texture* texture, float x, float y, float scale = 1.0f);

    // Etiqueta estirada a un rectangulo de tamano dado (p. ej. un fondo)
    Label(GameState* game, Texture* texture, float x, float y, float width, float height);

    bool update(float dt) override;
    void render() const override;

    void setPosition(float x, float y);
};

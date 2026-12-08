#pragma once

#include "GameObject.h"
#include "rectangle.h"

class Texture;

class Label : public GameObject
{
private:
    Rectangle rect;
    Texture* texture;

protected:
    const Rectangle& getRect() const { return rect; }

public:
    Label(GameState* state, const Rectangle& rect, Texture* texture);

    void render() const override; // dibuja la imagen en su rectángulo
    bool update(float delta) override; // mantiene la etiqueta en el estado
};

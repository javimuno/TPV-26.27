#pragma once

#include "GameObject.h"

class Texture;

/**
 * Numero entero no negativo dibujado cifra a cifra con la textura de
 * digitos (una fila de 10 frames, del 0 al 9). Es un objeto con valor fijo;
 * los metodos estaticos permiten dibujar o medir un numero que cambia
 * (como la puntuacion de la barra de informacion) sin crear objetos.
 */
class NumberLabel : public GameObject
{
private:
    Texture* digits;
    int value;
    float x;
    float y;

public:
    NumberLabel(GameState* game, Texture* digits, int value, float x, float y);

    bool update(float dt) override;
    void render() const override;

    // Dibuja value con su esquina superior izquierda en (x, y)
    static void renderNumber(const Texture* digits, int value, float x, float y);

    // Anchura en pixeles que ocupa value al dibujarlo
    static float width(const Texture* digits, int value);
};

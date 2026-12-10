#pragma once
#include "GameState.h"
class Texture;

/**
 * Menu de fin de partida. Muestra el nivel alcanzado y la puntuacion
 * obtenida, y ofrece volver al menu principal o salir del programa.
 */
class EndState : public GameState
{
private:
    // Posicion vertical de la primera fila y separacion entre filas
    static constexpr float FIRST_ROW_Y = 100.0f;
    static constexpr float ROW_GAP = 30.0f;

    // Separacion entre la etiqueta de una fila y su numero
    static constexpr float LABEL_GAP = 20.0f;

    // Separacion entre la ultima fila y los botones, y entre estos
    static constexpr float BUTTONS_GAP = 40.0f;

    // Anade una fila centrada con una etiqueta y un numero a su derecha.
    // Devuelve la posicion vertical donde empezaria la fila siguiente.
    float addInfoRow(Texture* label, int value, float y);

public:
    EndState(Game* game, int level, int score, SDL_Color backgroundColor);
    
    void render() const override;
};

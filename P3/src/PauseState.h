#pragma once

#include "GameState.h"

class PlayState;
class FileDialog;

/**
 * Menu de pausa. Se apila encima del PlayState que se esta jugando, al
 * que guarda un puntero para guardar o cargar la partida. Ese PlayState
 * sigue en la pila debajo de este estado, por lo que siempre sobrevive
 * mientras la pausa existe.
 */
class PauseState : public GameState
{
private:
    // Posicion vertical del primer boton y separacion entre botones
    static constexpr float FIRST_BUTTON_Y = 120.0f;
    static constexpr float BUTTON_GAP = 20.0f;

    PlayState* playState;

    // Cuadro de dialogo de guardado y carga. Pertenece a la lista de
    // objetos del estado, que lo destruye.
    FileDialog* fileDialog;

    void saveGame();
    void loadGame();
    void backToMainMenu();

public:
    // Transparencia (0-255) de la capa negra que oscurece la partida
    static constexpr Uint8 OVERLAY_ALPHA = 160;

    PauseState(Game* game, PlayState* playState);

    // Dibuja la partida detras, una capa negra translucida y los botones
    void render() const override;
};

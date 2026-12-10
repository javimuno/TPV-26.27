#pragma once
#include "GameState.h"

#include <string>

class FileDialog;

class MainMenuState : public GameState
{
private:
    // Posicion vertical del primer boton y separacion entre botones
    static constexpr float FIRST_BUTTON_Y = 220.0f;
    static constexpr float BUTTON_GAP = 30.0f;

    // Cuadro de dialogo para elegir la partida a cargar. Pertenece a la
    // lista de objetos del estado, que lo destruye.
    FileDialog* fileDialog;

    // Crea una partida nueva con los datos del archivo y la inicia.
    // Si el archivo no es valido avisa del error y permanece en el menu.
    void loadGame(const std::string& filename);

    // Anade una imagen que cubre toda la ventana. Debe anadirse antes que
    // el resto de objetos para que quede detras.
    void addBackground(Texture* texture);

public:
    MainMenuState(Game* game);

    void render() const override;
};

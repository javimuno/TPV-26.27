#pragma once

#include <SDL3/SDL.h>
#include <istream>
#include <list>
#include <random>
#include <string>

#include "gameState.h"
#include "rectangle.h"

class Bow;
class SceneObject;

// datos del game
class PlayState : public GameState
{
private:
    SDL_Color backgroundColor;
    std::mt19937_64 randomGenerator;

    static constexpr float BALLOON_WIDTH = 64.0f;
    static constexpr int BALLOON_MIN_COLOR = 0;
    static constexpr int BALLOON_MAX_COLOR = 6;
    static constexpr float BALLOON_MIN_SPEED_RATIO = 0.8f;
    static constexpr float BALLOON_MAX_SPEED_RATIO = 1.2f;
    static constexpr float BALLOON_AREA_START = 1.0f / 3.0f;
    static constexpr const char* LEVEL_ROOT = "../assets/levels/";
    // posición y tamaño iniciales del arco
    static constexpr float BOW_START_X = 100.0f;
    static constexpr float BOW_START_Y = 300.0f;
    static constexpr float BOW_WIDTH = 100.0f;
    static constexpr float BOW_HEIGHT = 100.0f;

    float balloonBaseSpeed;
    int currentLevel;
    int levelGoal;
    int score;

    int iniArrows_file;
    float balloonInterval_file;
    int initialButterflies;

    float balloonTimer;
    int arrowsInFlight;
    bool finished; // indica partida terminada

    Bow* mainBow; // acceso al arco para consultar y cambiar su munición
    std::list<SceneObject*> sceneObjects; // objetos dela escena

    void addBalloon(); // crea un globo con posición, color y velocidad aleatorios
    void addButterfly(); // crea una mariposa con posición y dirección aleatorias

    bool loadLevel(int levelNumber); // lee los datos del nivel
    void startLevel(); // crea arco y las mariposas iniciales

    void saveGame() const; // guarda partida
    void loadGame(); // recupera partida guardada
    void loadObjects(std::istream& file); // lee objetos del guardado
    void loadObject(const std::string& type, std::istream& values); // crea el objeto indicado

    bool readLevelOption(const std::string& option, std::istream& values); // lee una opción del nivel
    bool readBackgroundColor(std::istream& values); // lee el color del fondo

    

public:
    PlayState(Game* game);
    ~PlayState() override;

    void update(float delta) override; // actualiza la partida 
    void render() const override; // dibuja fondo y objetos
    void handleEvent(const SDL_Event& event) override; // entrada de teclado -> eventos

    int checkCollision(const Rectangle& rect); // chequea el impacto
    void changeScore(int points); // suma o resta puntos a la partida

    void arrowCreated(); // cuenta flecha en vuelo
    void arrowDestroyed(); // descuenta una flecha que ha desaparecido

    void addObject(SceneObject* object); // añade el objeto al estado y a las colisiones
    void removeObject(std::list<SceneObject*>::iterator it); // retira objeto 

    int randomInt(int min, int max); // int aleatorio
};

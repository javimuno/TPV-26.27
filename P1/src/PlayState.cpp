#include "PlayState.h"
#include "game.h"
#include "SceneObject.h"
#include "Bow.h"
#include "Arrow.h"
#include "Balloon.h"
#include "Butterfly.h"
#include "GameError.h"
#include "PauseState.h"

#include <fstream>
#include <filesystem>
#include <sstream>
#include <iostream>

PlayState::PlayState(Game* game)
    : GameState(game),
    backgroundColor{ 0, 0, 0, 255 },
    randomGenerator(std::random_device{}()),
    balloonBaseSpeed(65.0f),
    currentLevel(1),
    levelGoal(0),
    score(0),
    iniArrows_file(10),
    balloonInterval_file(0.5f),
    initialButterflies(0),
    balloonTimer(0.0f),
    arrowsInFlight(0),
    finished(false),
    mainBow(nullptr)
{
    try {
        // leemos los datos del primer nivel
        if (!loadLevel(currentLevel)) {
            throw FileNotFoundError(
                std::string(LEVEL_ROOT)
                + std::to_string(currentLevel) + ".txt");
        }

        // creamos los objetos iniciales de la partida
        startLevel();
    }
    catch (...) {
        // si falla la preparación, borramos lo que haya llegado a crearse
        clearObjects();
        throw;
    }
}


PlayState::~PlayState()
{
    // borramos los objetos mientras los datos de la partida siguen disponibles
    clearObjects();
}

// lee las flechas iniciales y el intervalo entre globos
// ignora el resto de opciones y lanza una excepcion si un valor no es valido
bool PlayState::loadLevel(int levelNumber)
{
    const std::string filename = LEVEL_ROOT + std::to_string(levelNumber) + ".txt";
    std::ifstream file(filename);
    if (!file.is_open()) {
        if (!std::filesystem::exists(filename)) {
            return false;
        }
        throw GameError("No se puede abrir: " + filename);
    }

    levelGoal = 0;
    finished = false;
    iniArrows_file = 0;
    initialButterflies = 0;
    backgroundColor = { 0, 0, 0, 255 };
    balloonBaseSpeed = 65.0f;

    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        std::istringstream values{ line };
        std::string option;
        if (!(values >> option) || option[0] == '#') {
            continue;
        }
        if (!readLevelOption(option, values)) {
            throw FileFormatError(filename, lineNumber,
                "Valor de " + option + " no valido");
        }
    }
    return true;
}

//si devuelve false el valor esta mal y loadlevel lanza excep con numero de linea
bool PlayState::readLevelOption(const std::string& option, std::istream& values)
{
    if (option == "arrows") {
        return (values >> iniArrows_file) && iniArrows_file >= 0;
    }
    if (option == "butterflies") {
        return (values >> initialButterflies) && initialButterflies >= 0;
    }
    if (option == "goal") {
        return (values >> levelGoal) && levelGoal >= 0;
    }
    if (option == "bgcolor") {
        return readBackgroundColor(values);
    }
    if (option == "baldelay") {
        int delay;
        if (!(values >> delay) || delay <= 0) {
            return false;
        }
        balloonInterval_file = delay / 1000.0f;
    }
    else if (option == "balspeed") {
        float speed;
        if (!(values >> speed) || speed <= 0.0f) {
            return false;
        }
        // El archivo da la velocidad en píxeles por milisegundo.
        balloonBaseSpeed = speed * 1000.0f;
    }
    return true;
}

bool PlayState::readBackgroundColor(std::istream& values)
{
    int red, green, blue;
    if (!(values >> red >> green >> blue) ||
        red < 0 || red > 255 || green < 0 || green > 255 ||
        blue < 0 || blue > 255) {
        return false;
    }

    backgroundColor = {
        static_cast<Uint8>(red),
        static_cast<Uint8>(green),
        static_cast<Uint8>(blue),
        255
    };
    return true;
}

void PlayState::addObject(SceneObject* object)
{
    // añadimos el objeto a la lista que lo actualiza
    GameState::addObject(object);

    // también lo apuntamos para consultar sus colisiones
    sceneObjects.push_back(object);

    // guardamos la posición que acaba de ocupar
    auto it = sceneObjects.end();
    --it;
    object->setListIterator(it);
}

void PlayState::removeObject(std::list<SceneObject*>::iterator it)
{
    sceneObjects.erase(it);
}

void PlayState::startLevel()
{
    // reiniciamos la espera para que aparezca el siguiente globo
    balloonTimer = 0.0f;

    Rectangle bowRect(
        { BOW_START_X, BOW_START_Y }, BOW_WIDTH, BOW_HEIGHT);

    Vector2D<> bowVelocity(0.0f, 0.0f);
    Texture* bowTexture = getGame()->getTexture(Game::BOW);

    mainBow = new Bow(
        bowRect, bowVelocity, bowTexture,
        iniArrows_file, false, this);

    addObject(mainBow);
    addEventListener(mainBow);

    // creamos las mariposas indicadas por el nivel
    for (int i = 0; i < initialButterflies; ++i) {
        addButterfly();
    }
}

// el generador de randoms int
int PlayState::randomInt(int min, int max)
{
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(randomGenerator);
}

// añadimos balloon con sus respectivos parametros aleatorios
void PlayState::addBalloon()
{
    // elegimos el color y la posición horizontal
    const int color = randomInt(BALLOON_MIN_COLOR, BALLOON_MAX_COLOR);

    const float minX = Game::WINDOW_WIDTH * BALLOON_AREA_START;
    const float maxX = Game::WINDOW_WIDTH - BALLOON_WIDTH;

    std::uniform_real_distribution<float> xDistribution(minX, maxX);
    const float x = xDistribution(randomGenerator);

    // variamos la velocidad alrededor de la indicada por el nivel
    const float minSpeed = balloonBaseSpeed * BALLOON_MIN_SPEED_RATIO;
    const float maxSpeed = balloonBaseSpeed * BALLOON_MAX_SPEED_RATIO;

    std::uniform_real_distribution<float> speedDistribution(minSpeed, maxSpeed);
    const float speed = speedDistribution(randomGenerator);

    Rectangle rect(
        { x, Game::WINDOW_HEIGHT }, BALLOON_WIDTH, BALLOON_WIDTH);

    // el signo negativo hace que el globo suba
    Vector2D<> velocity(0.0f, -speed);
    Texture* texture = getGame()->getTexture(Game::BALLOON);

    addObject(new Balloon(this, rect, velocity, texture, color));
}

//nos traemos también la creación de butterfly cons sus parámetros
void PlayState::addButterfly()
{
    constexpr int BUTTERFLY_WIDTH = 60;
    constexpr int BUTTERFLY_HEIGHT = 46;
    constexpr int MIN_SPEED_X = 25;
    constexpr int MAX_SPEED_X = 80;
    constexpr int MIN_SPEED_Y = 20;
    constexpr int MAX_SPEED_Y = 50;
    constexpr int MIN_X = Game::WINDOW_WIDTH / 3;

    const float x = static_cast<float>(
        randomInt(MIN_X, Game::WINDOW_WIDTH - BUTTERFLY_WIDTH));

    const float y = static_cast<float>(
        randomInt(0, Game::WINDOW_HEIGHT - BUTTERFLY_HEIGHT));

    float velocityX = static_cast<float>(randomInt(MIN_SPEED_X, MAX_SPEED_X));
    float velocityY = static_cast<float>(randomInt(MIN_SPEED_Y, MAX_SPEED_Y));

    // elegimos cada sentido por separado
    if (randomInt(0, 1) == 1) {
        velocityX = -velocityX;
    }

    if (randomInt(0, 1) == 1) {
        velocityY = -velocityY;
    }

    Rectangle rect({ x, y }, BUTTERFLY_WIDTH, BUTTERFLY_HEIGHT);
    Vector2D<> velocity(velocityX, velocityY);
    Texture* texture = getGame()->getTexture(Game::BUTTERFLY);

    addObject(new Butterfly(this, rect, velocity, texture));
}

//el registro de colisiones también
int PlayState::checkCollision(const Rectangle& rect)
{
    const int scoreBeforeHit = score;

    for (SceneObject* object : sceneObjects) {
        // nos quedamos con el primer objeto que acepta el impacto
        if (object->hit(rect)) {
            return score - scoreBeforeHit;
        }
    }

    return 0;
}

//puntuacion
void PlayState::changeScore(int points)
{
    score += points;
    std::cout << "Puntos totales: " << score << std::endl;
}

//incremento de flechas
void PlayState::arrowCreated()
{
    ++arrowsInFlight;
}

//decremento de flechas
void PlayState::arrowDestroyed()
{
    --arrowsInFlight;
}

void PlayState::update(float delta)
{
    // primero actualizamos los objetos y retiramos los que terminan
    GameState::update(delta);

    if (levelGoal > 0 && score >= levelGoal) {
        if (loadLevel(currentLevel + 1)) {
            ++currentLevel;

            // borramos el escenario anterior antes de crear el siguiente
            clearObjects();
            mainBow = nullptr;
            startLevel();
        }
        else {
            std::cout << "Victoria\n";
            finished = true;
        }
    }
    else {
        balloonTimer += delta;

        if (balloonTimer >= balloonInterval_file) {
            addBalloon();
            balloonTimer = 0.0f;
        }

        // esperamos a que termine la última flecha
        if (!mainBow->hasArrows() && arrowsInFlight == 0) {
            std::cout << "Fin de partida\n";
            finished = true;
        }
    }

    if (finished) {
        getGame()->popState();
    }
}

void PlayState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    // pintamos el fondo correspondiente al nivel
    SDL_SetRenderDrawColor(renderer,
        backgroundColor.r, backgroundColor.g,
        backgroundColor.b, backgroundColor.a);

    SDL_RenderClear(renderer);

    // cada objeto dibuja su parte
    GameState::render();
}

void PlayState::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_KEY_DOWN
        && event.key.key == SDLK_ESCAPE
        && !event.key.repeat) {

        mainBow->stopMoving();

        // la pausa queda encima y la partida deja de actualizarse
        getGame()->pushState(new PauseState(getGame()));
        return;
    }

    GameState::handleEvent(event);
}

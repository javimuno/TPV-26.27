
#include "PlayState.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

#include "game.h"
#include "texture.h"
#include "Bow.h"
#include "Arrow.h"
#include "Balloon.h"
#include "Butterfly.h"
#include "InfoBar.h"

#include "GameError.h"
#include "FileNotFoundError.h"
#include "FileFormatError.h"
#include "PauseState.h"
#include "EndState.h"
#include "Reward.h"


// --------------------------------------------------
// Constructor
// --------------------------------------------------

PlayState::PlayState(Game* game)
    : GameState(game),
    currentLevel(1),
    goal(0)
{
    // Cargar la configuración del primer nivel.
    loadLevel(1);

    // Crear el arco del jugador.
    // (el arco se registra como arco del jugador al entrar en la escena)
    addObject(
        new Bow(
            getGame()->getTexture(Game::BOW),
            { Game::WINDOW_WIDTH / 10.0f,
              Game::WINDOW_HEIGHT / 2.0f },
            { Game::GAME_SCALE, Game::GAME_SCALE },
            this
        )
    );

    // Crear las mariposas iniciales.
    createButterflies();

    // Crear la barra de información.
    infoBar = new InfoBar(this);
    GameState::addObject(infoBar);
}


// --------------------------------------------------
// Gestión de objetos
// --------------------------------------------------

void PlayState::addObject(SceneObject* obj)
{
    if (obj != nullptr)
    {
        GameState::addObject(obj);

        // Guardamos en el objeto su posicion en la lista de la escena
        sceneObjects.push_back(obj);
        obj->setSceneIterator(std::prev(sceneObjects.end()));
        obj->onAddedToScene();
    }
}


void PlayState::removeSceneObject(SceneObject::SceneIterator it)
{
    sceneObjects.erase(it);
}


void PlayState::registerBow(Bow* bow)
{
    playerBow = bow;
    addEventListener(bow);
}


void PlayState::unregisterBow(Bow* bow)
{
    removeEventListener(bow);

    if (playerBow == bow)
        playerBow = nullptr;
}


// Elimina todos los objetos de la escena salvo el arco del jugador, que
// se conserva al cambiar de nivel.
void PlayState::clearSceneObjects()
{
    auto it = sceneObjects.begin();

    while (it != sceneObjects.end())
    {
        SceneObject* obj = *it;
        ++it;   // avanzar antes: removeObject borra el nodo de obj

        if (obj != playerBow)
            removeObject(obj);
    }
}


// --------------------------------------------------
// Actualización y renderizado
// --------------------------------------------------

void PlayState::update(float delta)
{
    // Calcular el tiempo que debe avanzar el juego.
    // El contador del efecto siempre utiliza el tiempo real.
    float gameDelta = delta;

    if (slowMotionTimer > 0.0f)
    {
        float slowedTime = std::min(delta, slowMotionTimer);

        gameDelta -= slowedTime * 0.5f;

        slowMotionTimer -= delta;

        if (slowMotionTimer < 0.0f)
            slowMotionTimer = 0.0f;
    }

    // Actualizar todos los objetos del estado.
    GameState::update(gameDelta);

    // Una recompensa pudo terminar la partida durante la actualizacion
    if (ended)
        return;

    if (deadButterflies >= numButterflies)
    {
        endGame();
        return;
    }

    // Generar globos periódicamente.
    timerBallons += gameDelta;

    if (timerBallons >= balloonDelay / 1000.0f)
    {
        addBalloon();
        timerBallons = 0.0f;
    }

    // Comprobar si se ha alcanzado el objetivo: se pasa al siguiente nivel
    // o, si era el ultimo, termina la partida.
    if (goal > 0 && score >= goal)
        levelUpRequested = true;

    if (levelUpRequested)
    {
        levelUpRequested = false;
        changeLevel();

        if (ended)
            return;
    }

    // La partida termina cuando se agotan las flechas y la ultima que se
    // disparo ha salido de la pantalla y se ha destruido.
    if (numArrows <= 0 && arrowsInFlight == 0)
        endGame();
}


void PlayState::render() const
{
    renderScene();

    SDL_RenderPresent(getGame()->getRenderer());
}


void PlayState::renderScene() const
{
    renderBackground();

    GameState::render();
}

void PlayState::handleEvent(const SDL_Event& event)
{
    // Comprobar si se ha pulsado Escape
    if (event.type == SDL_EVENT_KEY_DOWN &&
        event.key.key == SDLK_ESCAPE &&
        !event.key.repeat)
    {
        // Al pausar el arco no recibira el KEY_UP: se detiene aqui
        if (playerBow != nullptr)
            playerBow->stop();

        getGame()->pushState(new PauseState(getGame(), this));
    }
    else
    {
        // Enviar el resto de eventos a los objetos del estado
        GameState::handleEvent(event);
    }
}


// --------------------------------------------------
// Colisiones
// --------------------------------------------------

bool PlayState::checkCollision(const Rectangle& rect, Arrow* arrow)
{
    collidingArrow = arrow;

    bool hit = false;

    for (auto it = sceneObjects.begin(); !hit && it != sceneObjects.end(); ++it)
        hit = (*it)->hit(rect);

    collidingArrow = nullptr;

    return hit;
}


void PlayState::balloonPopped(int points)
{
    int bonus = 0;

    if (collidingArrow != nullptr)
        bonus = BONUS_PER_BALLOON * collidingArrow->registerPop();

    addScore(points + bonus);
}


// --------------------------------------------------
// Flechas y puntuación
// --------------------------------------------------

void PlayState::addArrow(
    const Point2D<float>& pos,
    const Vector2D<float>& vel)
{
    addObject(
        new Arrow(
            getGame()->getTexture(Game::ARROW),
            pos,
            { Game::GAME_SCALE, Game::GAME_SCALE },
            vel,
            this
        )
    );
}


void PlayState::butterflyDied()
{
    deadButterflies++;
}

void PlayState::updateNumArrows()
{
    --numArrows;
}


void PlayState::addScore(int points)
{
    score += points;

    if (score < 0)
        score = 0;

    std::cout << "Score: " << score << std::endl;
}


int PlayState::getScore() const
{
    return score;
}


int PlayState::getArrows() const
{
    return numArrows;
}


void PlayState::arrowEnteredScene()
{
    ++arrowsInFlight;
}


void PlayState::arrowLeftScene()
{
    --arrowsInFlight;
}

void PlayState::activateSlowMotion()
{
    slowMotionTimer = SLOW_MOTION_DURATION;
}


// --------------------------------------------------
// Creación de globos y mariposas
// --------------------------------------------------

void PlayState::addBalloon()
{
    const float minX = Game::WINDOW_WIDTH / 3.0f;

    const float maxX = Game::WINDOW_WIDTH -
        getGame()->getTexture(Game::BALLOON)->getFrameWidth()
        * Game::GAME_SCALE;

    std::uniform_real_distribution<float> posDist(minX, maxX);

    const float posX = posDist(randomGenerator);

    // La velocidad base del nivel (balspeed) varia aleatoriamente en cada globo
    std::uniform_real_distribution<float> speedDist(
        MIN_BALLOON_SPEED_FACTOR,
        MAX_BALLOON_SPEED_FACTOR
    );

    const float speed = balloonSpeed * speedDist(randomGenerator);

    const Point2D<float> position{
        posX,
        static_cast<float>(Game::WINDOW_HEIGHT)
    };

    const Vector2D<float> velocity{
        0.0f,
        -speed
    };

    // Cada fila de la textura es un color de globo
    std::uniform_int_distribution<int> colorDist(
        0,
        getGame()->getTexture(Game::BALLOON)->getNumRows() - 1
    );

    const int color = colorDist(randomGenerator);

    addObject(
        new Balloon(
            getGame()->getTexture(Game::BALLOON),
            position,
            { Game::GAME_SCALE, Game::GAME_SCALE },
            velocity,
            this,
            color,
            balloonPoints
        )
    );
}


void PlayState::createButterflies()
{
    for (int i = 0; i < numButterflies; i++)
    {
        Point2D<float> position = randomPosition();
        Vector2D<float> velocity = randomVelocity();

        addObject(
            new Butterfly(
                getGame()->getTexture(Game::BUTTERFLY),
                position,
                {
                    Game::BUTTERFLY_SCALE,
                    Game::BUTTERFLY_SCALE
                },
                velocity,
                this
            )
        );
    }
}


Point2D<float> PlayState::randomPosition() const
{
    float x = static_cast<float>(
        rand() % (Game::WINDOW_WIDTH - 50)
        );

    float y = static_cast<float>(
        rand() % (Game::WINDOW_HEIGHT - 50)
        );

    return Point2D<float>(x, y);
}


Vector2D<float> PlayState::randomVelocity() const
{
    float angle = static_cast<float>(
        static_cast<double>(rand()) / RAND_MAX
        * 2.0 * 3.14159265
        );

    float velocity = static_cast<float>(
        50.0 + static_cast<double>(rand()) / RAND_MAX * 50.0
        );

    float x = cos(angle) * velocity;
    float y = sin(angle) * velocity;

    return Vector2D<float>(x, y);
}


// --------------------------------------------------
// Guardar partida
// --------------------------------------------------

void PlayState::saveGame(const std::string& filename) const
{
    std::ofstream file(filename);

    if (!file.is_open())
        throw FileNotFoundError(filename);

    file << "GAME 1\n";

    file << currentLevel << " "
        << score << " "
        << numArrows << " "
        << timerBallons << " "
        << deadButterflies << "\n";

    // El arco tambien esta en la lista de objetos y se guarda con ellos
    file << sceneObjects.size() << "\n";

    for (SceneObject* obj : sceneObjects)
        obj->save(file);

    if (!file.good())
        throw FileNotFoundError(filename);
}


// --------------------------------------------------
// Cargar partida
// --------------------------------------------------

void PlayState::loadGame(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
        throw FileNotFoundError(filename);

    readGameHeader(file, filename);

    int savedLevel;
    int savedScore;
    int savedArrows;
    int savedDeadButterflies;
    float savedTimer;

    readGameData(
        file,
        filename,
        savedLevel,
        savedScore,
        savedArrows,
        savedTimer,
        savedDeadButterflies
    );

    size_t numObjects;

    if (!(file >> numObjects))
        throw FileFormatError(
            filename,
            FIRST_OBJECT_LINE - 1,
            "Error al leer el numero de objetos"
        );

    // Los objetos se leen enteros antes de tocar la partida actual:
    // si el archivo es incorrecto se lanza la excepcion sin cambios.
    SceneObjectList loaded = readSceneObjects(
        file,
        filename,
        savedLevel,
        numObjects,
        savedDeadButterflies
    );

    // Todo correcto: se sustituye la partida actual, arco incluido (el
    // guardado trae el suyo, con su posicion).
    clearSceneObjects();

    if (playerBow != nullptr)
        removeObject(playerBow);

    currentLevel = savedLevel;
    score = savedScore;
    levelUpRequested = false;
    numArrows = savedArrows;
    timerBallons = savedTimer;
    deadButterflies = savedDeadButterflies;

    for (std::unique_ptr<SceneObject>& obj : loaded)
        addObject(obj.release());   // ahora los gestiona GameState
}


// Lee los objetos de la partida guardada sin anadirlos a la escena.
// Los objetos dependen de la configuracion del nivel (por ejemplo, los
// puntos de los globos), asi que hay que cargarla antes; si algo falla se
// restaura la del nivel en curso.
PlayState::SceneObjectList PlayState::readSceneObjects(
    std::ifstream& file,
    const std::string& filename,
    int level,
    size_t numObjects, int savedDeadButterflies)
{
    const int previousLevel = currentLevel;
    const int previousArrows = numArrows;

    try
    {
        loadLevel(level);

        if (savedDeadButterflies > numButterflies)
        {
            throw FileFormatError(
                filename,
                2,
                "El numero de mariposas muertas supera el total del nivel"
            );
        }

        return loadSceneObjects(file, filename, numObjects);
    }
    catch (...)
    {
        loadLevel(previousLevel);
        numArrows = previousArrows;

        throw;
    }
}


void PlayState::readGameHeader(
    std::ifstream& file,
    const std::string& filename)
{
    std::string header;
    int version;

    if (!(file >> header >> version) ||
        header != "GAME" || version != 1)
    {
        throw FileFormatError(
            filename,
            1,
            "Cabecera incorrecta"
        );
    }
}


void PlayState::readGameData(
    std::ifstream& file,
    const std::string& filename,
    int& savedLevel,
    int& savedScore,
    int& savedArrows,
    float& savedTimer,
    int& savedDeadButterflies)
{
    if (!(file >> savedLevel >> savedScore >> savedArrows >> savedTimer >> savedDeadButterflies))
    {
        throw FileFormatError(
            filename,
            2,
            "Error al leer los datos generales"
        );
    }

    if (savedLevel < 1)
        throw FileFormatError(
            filename,
            2,
            "El nivel debe ser mayor que cero"
        );

    if (savedScore < 0)
        throw FileFormatError(
            filename,
            2,
            "La puntuacion no puede ser negativa"
        );

    if (savedArrows < 0)
        throw FileFormatError(
            filename,
            2,
            "El numero de flechas no puede ser negativo"
        );

    if (savedTimer < 0 || !std::isfinite(savedTimer))
        throw FileFormatError(
            filename,
            2,
            "El temporizador no es valido"
        );
}

PlayState::SceneObjectList PlayState::loadSceneObjects(
    std::ifstream& file,
    const std::string& filename,
    size_t numObjects)
{
    SceneObjectList objects;
    size_t lineno = FIRST_OBJECT_LINE;
    size_t numBows = 0;

    for (size_t i = 0; i < numObjects; i++, lineno++)
    {
        std::string type;

        if (!(file >> type))
            throw FileFormatError(
                filename,
                lineno,
                "Falta el tipo de objeto"
            );

        try
        {
            // Contamos los arcos antes de crear los objetos
            if (type == "BOW")
                numBows++;

            std::unique_ptr<SceneObject> obj(
                createSceneObject(type, file, filename, lineno)
            );

            objects.push_back(std::move(obj));
        }
        catch (const FileFormatError&)
        {
            throw;
        }
        catch (const GameError& e)
        {
            throw FileFormatError(filename, lineno, e.what());
        }
    }

    // El jugador necesita exactamente un arco
    if (numBows != 1)
        throw FileFormatError(
            filename,
            FIRST_OBJECT_LINE + numObjects,
            "La partida debe tener exactamente un arco"
        );

    return objects;
}

SceneObject* PlayState::createSceneObject(
    const std::string& type,
    std::ifstream& file,
    const std::string& filename,
    size_t lineno)
{
    if (type == "BOW")
        return new Bow(file, this);

    else if (type == "ARROW")
        return new Arrow(file, this);

    else if (type == "BALLOON")
        return new Balloon(file, this, balloonPoints);

    else if (type == "BUTTERFLY")
        return new Butterfly(file, this);

    else if (type == "REWARD")
        return new Reward(file, this);

    throw FileFormatError(
        filename,
        lineno,
        "Tipo de objeto desconocido: " + type
    );
}


// --------------------------------------------------
// Configuración de niveles
// --------------------------------------------------

std::string PlayState::levelFilename(int numLevel)
{
    return std::string(LEVELS_DIR) + std::to_string(numLevel) + ".txt";
}


bool PlayState::levelExists(int numLevel)
{
    return std::ifstream(levelFilename(numLevel)).is_open();
}


// Este estado sigue vivo hasta que acabe la actualizacion (lo mantiene la
// maquina de estados), asi que es seguro sustituirlo desde update.
void PlayState::endGame()
{
    // Puede pedirse varias veces en un mismo fotograma (por ejemplo, una
    // recompensa de subida de nivel en el ultimo nivel y fin de flechas)
    if (ended)
        return;

    ended = true;
    getGame()->replaceState(new EndState(getGame(), currentLevel, score, getBackgroundColor()));
}


// Pasa al siguiente nivel o, si era el ultimo, termina la partida.
// Solo cambia la configuracion de la partida, por lo que es seguro
// llamarlo mientras se estan actualizando los objetos.
void PlayState::levelUp()
{
    levelUpRequested = true;
}


void PlayState::changeLevel()
{
    if (!levelExists(currentLevel + 1))
    {
        endGame();
        return;
    }

    // Los objetos del nivel anterior no pasan al siguiente
    clearSceneObjects();

    // Cada nivel empieza con puntuacion 0 y con las flechas que indica su
    // archivo de configuracion (loadLevel)
    currentLevel++;
    score = 0;
    timerBallons = 0.0f;
    deadButterflies = 0;

    loadLevel(currentLevel);
    createButterflies();
}


void PlayState::addArrows(int amount)
{
    numArrows += amount;
}


void PlayState::dropReward(const Rectangle& balloonRect)
{
    if (!std::bernoulli_distribution(REWARD_PROBABILITY)(randomGenerator))
        return;

    std::uniform_int_distribution<int> typeDist(
        0,
        static_cast<int>(Reward::Type::NUM_TYPES) - 1
    );

    Texture* texture = getGame()->getTexture(Game::REWARDS);

    const float width = texture->getFrameWidth() * REWARD_SCALE;
    const float height = texture->getFrameHeight() * REWARD_SCALE;

    // Centrar la recompensa en el globo
    const Point2D<float> position{
        balloonRect.getTopLeftCorner().getX()
            + (balloonRect.getWidth() - width) / 2.0f,
        balloonRect.getTopLeftCorner().getY()
            + (balloonRect.getHeight() - height) / 2.0f
    };

    addObject(
        new Reward(
            texture,
            position,
            { REWARD_SCALE, REWARD_SCALE },
            this,
            static_cast<Reward::Type>(typeDist(randomGenerator))
        )
    );
}


void PlayState::loadLevel(const int numLevel)
{
    // Si el archivo no define goal, el nivel no se supera por puntos
    goal = 0;

    const std::string levelPath = levelFilename(numLevel);

    std::ifstream file(levelPath);

    if (!file.is_open())
        throw FileNotFoundError(levelPath);

    std::string line;
    size_t lineno = 0;

    while (std::getline(file, line))
    {
        lineno++;

        std::istringstream iss(line);
        std::string keyword;

        iss >> keyword;

        if (keyword.empty() || keyword[0] == '#')
            continue;

        parseLevelLine(
            iss,
            keyword,
            levelPath,
            lineno
        );
    }

    if (file.bad())
        throw FileFormatError(
            levelPath,
            lineno,
            "Error al leer el fichero de configuracion"
        );
}


void PlayState::checkExtraData(
    std::istringstream& iss,
    const std::string& filename,
    size_t lineno)
{
    std::string extra;

    if (iss >> extra)
        throw FileFormatError(
            filename,
            lineno,
            "Sobran datos en la linea"
        );
}


int PlayState::readNonNegativeInt(
    std::istringstream& iss,
    const std::string& keyword,
    const std::string& filename,
    size_t lineno)
{
    int n;

    if (!(iss >> n))
        throw FileFormatError(
            filename,
            lineno,
            keyword + " necesita un numero entero"
        );

    if (n < 0)
        throw FileFormatError(
            filename,
            lineno,
            keyword + " no puede ser negativo"
        );

    checkExtraData(iss, filename, lineno);

    return n;
}


void PlayState::parseLevelLine(
    std::istringstream& iss,
    const std::string& keyword,
    const std::string& filename,
    size_t lineno)
{
    if (keyword == "arrows")
    {
        numArrows = readNonNegativeInt(
            iss, keyword, filename, lineno
        );
    }
    else if (keyword == "baldelay")
    {
        if (!(iss >> balloonDelay))
            throw FileFormatError(
                filename,
                lineno,
                "baldelay necesita un numero"
            );

        if (balloonDelay <= 0 || !std::isfinite(balloonDelay))
            throw FileFormatError(
                filename,
                lineno,
                "baldelay debe ser positivo"
            );

        checkExtraData(iss, filename, lineno);
    }
    else if (keyword == "bgcolor")
    {
        int r, g, b;

        if (!(iss >> r >> g >> b))
            throw FileFormatError(
                filename,
                lineno,
                "bgcolor necesita tres valores RGB"
            );

        if (r < 0 || r > 255 ||
            g < 0 || g > 255 ||
            b < 0 || b > 255)
        {
            throw FileFormatError(
                filename,
                lineno,
                "Los valores RGB deben estar entre 0 y 255"
            );
        }

        checkExtraData(iss, filename, lineno);

        setBackgroundColor(
            static_cast<Uint8>(r),
            static_cast<Uint8>(g),
            static_cast<Uint8>(b)
        );
    }
    else if (keyword == "balpoints")
    {
        balloonPoints = readNonNegativeInt(
            iss, keyword, filename, lineno
        );
    }
    else if (keyword == "balspeed")
    {
        float v;

        if (!(iss >> v))
            throw FileFormatError(
                filename,
                lineno,
                "balspeed necesita un numero"
            );

        if (v <= 0 || !std::isfinite(v))
            throw FileFormatError(
                filename,
                lineno,
                "balspeed debe ser positivo"
            );

        checkExtraData(iss, filename, lineno);

        balloonSpeed = v * 1000;
    }
    else if (keyword == "goal")
    {
        goal = readNonNegativeInt(
            iss, keyword, filename, lineno
        );
    }
    else if (keyword == "butterflies")
    {
        numButterflies = readNonNegativeInt(
            iss, keyword, filename, lineno
        );
    }

    // Las palabras clave desconocidas se ignoran.
}

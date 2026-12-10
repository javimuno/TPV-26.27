
#pragma once

#include "GameState.h"

#include <list>
#include <string>
#include <fstream>
#include <sstream>

#include <SDL3/SDL.h>

#include "SceneObject.h"
#include "vector2D.h"
#include "rectangle.h"
#include <memory>
#include <random>
#include <vector>

class Game;
class Arrow;
class Bow;
class InfoBar;
class Texture;

class PlayState : public GameState
{
private:
    // Objetos de la escena. GameState mantiene la propiedad
    // de los objetos mediante su lista de GameObject.
    std::list<SceneObject*> sceneObjects;

    Bow* playerBow = nullptr;
    InfoBar* infoBar = nullptr;

    // Datos de la partida
    int numArrows = 0;

    // Flechas que siguen en la escena. La partida no acaba hasta que se
    // agoten las flechas y desaparezca la ultima que se disparo.
    int arrowsInFlight = 0;

    float balloonDelay = 0.0f;
    float timerBallons = 0.0f;
    float balloonSpeed = 0.0f;

    int balloonPoints = 0;
    int score = 0;          // puntos del nivel en curso (se reinicia al cambiar)
    int numButterflies = 0;
    int deadButterflies = 0;

    int currentLevel = 0;
    int goal = 0;

    // Tiempo restante del efecto de ralentización
    float slowMotionTimer = 0.0f;

    // Duración del efecto
    static constexpr float SLOW_MOTION_DURATION = 10.0f;

    // Probabilidad de que un globo libere una recompensa al explotar
    static constexpr float REWARD_PROBABILITY = 0.25f;

    // Rango de la variacion aleatoria de la velocidad de cada globo,
    // como proporcion de la velocidad base del nivel
    static constexpr float MIN_BALLOON_SPEED_FACTOR = 0.8f;
    static constexpr float MAX_BALLOON_SPEED_FACTOR = 1.2f;

    // Bonificacion por globo ya explotado por la misma flecha: el n-esimo
    // globo de una flecha suma (n-1) * BONUS_PER_BALLOON puntos extra
    static constexpr int BONUS_PER_BALLOON = 5;

    // Escala con la que se dibujan las recompensas
    static constexpr float REWARD_SCALE = 1.0f;

    // Indica que la partida ya ha terminado y se ha pedido el EndState
    bool ended = false;

    // Una recompensa pide subir de nivel en mitad de la actualizacion de los
    // objetos; el cambio se aplica al terminarla
    bool levelUpRequested = false;

    // Flecha cuya colision se esta comprobando (para la bonificacion)
    Arrow* collidingArrow = nullptr;

    // Creación y gestión de objetos
    void addBalloon();
    void createButterflies();

    Point2D<float> randomPosition() const;
    Vector2D<float> randomVelocity() const;

    // Quita todos los objetos de la escena salvo el arco
    void clearSceneObjects();

    // Pasa al siguiente nivel (o termina si no existe) vaciando la escena
    void changeLevel();

    // Guardado y carga
    using SceneObjectList = std::vector<std::unique_ptr<SceneObject>>;

    // Primera linea del archivo de partida en la que hay objetos
    static constexpr size_t FIRST_OBJECT_LINE = 4;

    void readGameHeader(std::ifstream& file,
        const std::string& filename);

    void readGameData(std::ifstream& file,
        const std::string& filename,
        int& savedLevel,
        int& savedScore,
        int& savedArrows,
        float& savedTimer,
        int& savedDeadButterflies);

    SceneObjectList readSceneObjects(std::ifstream& file,
        const std::string& filename,
        int level,
        size_t numObjects, int savedDeadButterflies);

    SceneObjectList loadSceneObjects(std::ifstream& file,
        const std::string& filename,
        size_t numObjects);

    SceneObject* createSceneObject(const std::string& type,
        std::ifstream& file,
        const std::string& filename,
        size_t lineno);

    // Configuración de niveles
    void loadLevel(const int numLevel);

    // Carpeta de los archivos de configuracion de los niveles
    static constexpr const char* LEVELS_DIR = "../assets/levels/";

    // Ruta del archivo de configuracion de un nivel
    static std::string levelFilename(int numLevel);

    // Indica si existe el archivo de configuracion del nivel. El ultimo
    // nivel del juego es aquel cuyo siguiente no existe.
    static bool levelExists(int numLevel);

    // Termina la partida y pasa al menu de fin
    void endGame();

    void parseLevelLine(std::istringstream& iss,
        const std::string& keyword,
        const std::string& filename,
        size_t lineno);

    void checkExtraData(std::istringstream& iss,
        const std::string& filename,
        size_t lineno);

    int readNonNegativeInt(std::istringstream& iss,
        const std::string& keyword,
        const std::string& filename,
        size_t lineno);

    std::mt19937_64 randomGenerator{ std::random_device{}() };

public:
    // Filtro de archivos de partida para los cuadros de dialogo
    static constexpr const char* SAVE_FILTER_NAME = "Partidas guardadas";
    static constexpr const char* SAVE_FILTER_PATTERN = "txt";

    PlayState(Game* game);
    ~PlayState() override = default;

    // Métodos propios del estado
    void update(float delta) override;
    void render() const override;

    // Dibuja la escena (fondo y objetos) sin presentar el fotograma. Lo usa
    // la pausa para mostrar la partida detras de su capa translucida.
    void renderScene() const;
    void handleEvent(const SDL_Event& event) override;

    // Gestión de objetos de la escena
    using GameState::addObject;
    void addObject(SceneObject* obj);

    // Quita un objeto de la lista de la escena en O(1). No lo destruye:
    // de eso se encarga GameState.
    void removeSceneObject(SceneObject::SceneIterator it);

    // Comprueba si el rectangulo golpea algun objeto. Si lo lanza una
    // flecha se pasa para bonificar al que explota varios globos con ella.
    bool checkCollision(const Rectangle& rect, Arrow* arrow = nullptr);

    // Lo llama el arco al entrar y salir de la escena
    void registerBow(Bow* bow);
    void unregisterBow(Bow* bow);

    // Lo llaman los globos al explotar: suma sus puntos mas la bonificacion
    // si los ha explotado una flecha que ya habia explotado otros globos.
    void balloonPopped(int points);

    // Con probabilidad REWARD_PROBABILITY crea una recompensa de tipo
    // aleatorio centrada en el rectangulo del globo que acaba de explotar.
    void dropReward(const Rectangle& balloonRect);

    // Efectos de las recompensas. levelUp solo lo solicita: el cambio de
    // nivel se hace al acabar de actualizar los objetos.
    void levelUp();
    void addArrows(int amount);

    // Acciones de la partida
    void addArrow(const Vector2D<float>& pos,
        const Vector2D<float>& vel);

    void butterflyDied();

    void updateNumArrows();
    void addScore(int points);

    int getScore() const;
    int getArrows() const;

    // Lo llaman las flechas al entrar y salir de la escena
    void arrowEnteredScene();
    void arrowLeftScene();

    void activateSlowMotion();

    // Guarda la partida en el archivo indicado.
    // Lanza una excepcion si no se puede escribir.
    void saveGame(const std::string& filename) const;

    // Carga la partida del archivo indicado. Lanza una excepcion si el
    // archivo no existe o es incorrecto, en cuyo caso la partida actual
    // queda como estaba.
    void loadGame(const std::string& filename);
};

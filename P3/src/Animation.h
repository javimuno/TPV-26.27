#pragma once

#include <iosfwd>

/**
 * Animacion por fotogramas: avanza de fotograma segun el tiempo que se le
 * indica. Puede ser ciclica (vuelve al primer fotograma tras el ultimo) o
 * terminar tras mostrar el ultimo fotograma durante su tiempo completo.
 */
class Animation
{
private:
    int numFrames;
    float frameTime;    // segundos que se muestra cada fotograma
    bool loop;

    int frame = 0;
    float timer = 0.0f; // tiempo acumulado en el fotograma actual
    bool finished = false;

public:
    Animation(int numFrames, float frameTime, bool loop);

    // Avanza la animacion delta segundos. Es independiente de la
    // velocidad de actualizacion: si delta abarca varios fotogramas,
    // los recorre todos.
    void update(float delta);

    // Vuelve al primer fotograma
    void restart();

    int getFrame() const { return frame; }

    // Solo para animaciones no ciclicas: el ultimo fotograma ya se ha
    // mostrado durante todo su tiempo.
    bool hasFinished() const { return finished; }

    // Escribe "fotograma tiempo" (sin salto de linea final)
    void save(std::ostream& os) const;

    // Lee lo escrito por save. Devuelve false, sin modificar la
    // animacion, si no se puede leer o los datos no son validos.
    bool load(std::istream& is);
};

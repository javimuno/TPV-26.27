#pragma once

#include "MobileObject.h"
#include "Animation.h"
#include "EventHandler.h"

#include <iosfwd>

class PlayState;

/**
 * Recompensa que libera un globo al explotar. Desciende por la pantalla
 * mostrando una animacion de rotacion y, si una flecha la alcanza, aplica
 * su efecto al PlayState y desaparece. Si llega al borde inferior sin ser
 * capturada, simplemente se destruye.
 */
class Reward : public MobileObject, public EventHandler
{
public:
    // El valor de cada tipo es tambien su fila en la textura rewards.png
    enum class Type
    {
        LEVEL_UP,       // pasar al siguiente nivel
        EXTRA_ARROWS,   // obtener flechas extra
        SLOW_MOTION,
        NUM_TYPES
    };

    // Flechas que concede una recompensa EXTRA_ARROWS
    static constexpr int NUM_EXTRA_ARROWS = 3;

private:
    static constexpr float FALL_SPEED = 50.0f;
    static constexpr float ANIMATION_FRAME_TIME = 0.08f;

    Type type;
    bool captured = false;

    // Rotacion de la recompensa: los fotogramas son las columnas de la textura
    Animation animation;

    void applyEffect() const;

    // Marca la recompensa como capturada y aplica su efecto una sola vez.
    // Devuelve false si ya estaba capturada.
    bool capture();

protected:
    bool specificUpdate(float delta) override;

public:
    Reward(Texture* text, const Point2D<float>& pos,
        const Vector2D<float>& dim, PlayState* g, Type type);

    Reward(std::istream& is, PlayState* g);

    virtual ~Reward() = default;

    bool hit(const Rectangle& other) override;

    // Captura con el raton: un clic izquierdo sobre la recompensa
    void handleEvent(const SDL_Event& event) override;

    // Mientras esta en la escena es oyente de eventos del estado
    void onAddedToScene() override;
    void onRemoved() override;

    void render() const override;
    void save(std::ostream& os) const override;
};

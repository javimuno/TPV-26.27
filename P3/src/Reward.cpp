#include <stdexcept>
#include "Reward.h"

#include "FileFormatError.h"
#include "game.h"
#include "PlayState.h"
#include "GameState.h"

Reward::Reward(Texture* text, const Point2D<float>& pos,
    const Vector2D<float>& dim, PlayState* g, Type type)
    : MobileObject(text, pos, dim, { 0.0f, FALL_SPEED }, g),
    type(type),
    animation(text->getNumColumns(), ANIMATION_FRAME_TIME, true)
{
}

Reward::Reward(std::istream& is, PlayState* g)
    : MobileObject(is, g->getGame()->getTexture(Game::REWARDS), g),
    type(Type::LEVEL_UP),
    animation(texture->getNumColumns(), ANIMATION_FRAME_TIME, true)
{
    int savedType;

    if (!(is >> savedType >> captured) || !animation.load(is))
        throw GameError("Error al leer los datos de Reward");

    if (savedType < 0 || savedType >= static_cast<int>(Type::NUM_TYPES))
        throw GameError("Tipo de recompensa desconocido: " + std::to_string(savedType));

    type = static_cast<Type>(savedType);
}

// Una flecha captura la recompensa: se aplica el efecto una sola vez y
// se marca para que update la destruya (no se borra aqui porque esta
// llamada ocurre durante la actualizacion de otro objeto).
bool Reward::hit(const Rectangle& other)
{
    if (captured || !rect->hasIntersection(other))
        return false;

    captured = true;
    applyEffect();

    return true;
}

void Reward::applyEffect() const
{
    switch (type)
    {
    case Type::LEVEL_UP:
        getState()->levelUp();
        break;

    case Type::EXTRA_ARROWS:
        getState()->addArrows(NUM_EXTRA_ARROWS);
        break;

    case Type::SLOW_MOTION:
        getState()->activateSlowMotion();
        break;

    default:
        break;
    }
}

bool Reward::specificUpdate(float delta)
{
    if (captured)
        return false;

    animation.update(delta);

    // Sigue viva mientras no haya desaparecido por el borde inferior
    return rect->getTopLeftCorner().getY() < Game::WINDOW_HEIGHT;
}

void Reward::render() const
{
    // Una recompensa capturada ya no se ve aunque siga un fotograma en la lista
    if (captured)
        return;

    int row = static_cast<int>(type);

    if (type == Type::SLOW_MOTION)
        row = 3;

    texture->renderFrame(
        rect->to_sdl(),
        row,
        animation.getFrame()
    );
}

void Reward::save(std::ostream& os) const
{
    os << "REWARD ";
    MobileObject::save(os);
    os << static_cast<int>(type) << " "
        << captured << " ";
    animation.save(os);
    os << "\n";
}

#include <stdexcept>
#include "Balloon.h"
#include "vector2D.h"
#include "game.h"
#include "texture.h"
#include "FileFormatError.h"
#include "PlayState.h"
#include "GameState.h"

Balloon::Balloon(Texture* text, const Point2D<float>& pos, const Point2D<float>& dim, const Vector2D<float>& vel, PlayState* g, int c, int p)
	: MobileObject(text, pos, dim, vel, g),
	color(c),
	points(p),
	explosion(text->getNumColumns(), EXPLOSION_FRAME_TIME, false)
{
}

Balloon::Balloon(std::istream& is, PlayState* g, int p)
	: MobileObject(is, g->getGame()->getTexture(Game::BALLOON), g),
	color(0),
	points(p),
	exploded(false),
	explosion(texture->getNumColumns(), EXPLOSION_FRAME_TIME, false)
{
	if (!(is >> color >> exploded) || !explosion.load(is))
		throw GameError("Error al leer los datos de Balloon");

	if (color < 0 || color >= texture->getNumRows())
		throw GameError("Color de globo fuera de rango");
}

void Balloon::render() const
{
	const int frame = exploded ? explosion.getFrame() : 0;

	texture->renderFrame(rect->to_sdl(), color, frame);
}

bool Balloon::hit(const Rectangle& obj)
{
	if (exploded || !rect->hasIntersection(obj))
		return false;

	// Empieza la animacion de explosion
	exploded = true;
	explosion.restart();

	getState()->balloonPopped(points);

	return true;
}

bool Balloon::specificUpdate(float delta)
{
	if (exploded)
		return updateExplosion(delta);

	// Sigue vivo mientras no salga por el borde superior
	const float bottomY = rect->getTopLeftCorner().getY() + rect->getHeight();

	return bottomY > 0.0f;
}

// Avanza la explosion. Al terminar su ultimo fotograma el globo desaparece
// y, con cierta probabilidad, libera una recompensa en su lugar. Asi la
// flecha que lo reventó ya ha tenido tiempo de pasar de largo.
bool Balloon::updateExplosion(float delta)
{
	explosion.update(delta);

	if (!explosion.hasFinished())
		return true;

	getState()->dropReward(*rect);

	return false;
}

void Balloon::save(std::ostream& os) const {
	os << "BALLOON ";
	MobileObject::save(os);
	os << color << " "
		<< exploded << " ";
	explosion.save(os);
	os << "\n";
}

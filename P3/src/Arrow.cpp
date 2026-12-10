#include <stdexcept>
#include "Arrow.h"
#include "game.h"
#include "PlayState.h"
#include "GameError.h"

bool Arrow::specificUpdate(float delta)
{
    float posLeft = rect->getTopLeftCorner().getX();

    float tipWidth = rect->getWidth() * 0.20f;

    Point2D<float> tipPosition(
        rect->getTopLeftCorner().getX() + rect->getWidth() - tipWidth,
        rect->getTopLeftCorner().getY()
    );

    Rectangle tip(tipPosition, tipWidth, rect->getHeight());

    getState()->checkCollision(tip, this);

    return posLeft < Game::WINDOW_WIDTH;
}

Arrow::Arrow(Texture* text, const Point2D<float>& pos, const Point2D<float>& dim, const Vector2D<float>& vel, PlayState* g)
	: MobileObject(text, pos, dim, vel, g) {}

Arrow::Arrow(std::istream& is, PlayState* g)
    : MobileObject(is, g->getGame()->getTexture(Game::ARROW), g)
{
    if (!(is >> balloonsPopped) || balloonsPopped < 0)
        throw GameError("Error al leer los datos de Arrow");
}

void Arrow::onAddedToScene()
{
	getState()->arrowEnteredScene();
}

void Arrow::onRemoved()
{
	MobileObject::onRemoved();
	getState()->arrowLeftScene();
}

bool Arrow::hit(const Rectangle& other)
{
	return false;
}

void Arrow::save(std::ostream& os) const {
    os << "ARROW ";
    MobileObject::save(os);
    os << balloonsPopped << "\n";
}

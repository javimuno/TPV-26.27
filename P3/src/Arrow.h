#pragma once
#include "MobileObject.h"
#include "vector2D.h"
//#include "rectangle.h"
class Rectangle;
class Texture;
class Game;
class PlayState;
class Arrow : public MobileObject
{
private:
	// Globos que esta flecha ha explotado hasta ahora
	int balloonsPopped = 0;

protected:
	bool specificUpdate(float delta) override;

public:

	Arrow(Texture* text, const Point2D<float>& pos, const Point2D<float>& dim, const Vector2D<float>& vel, PlayState* g);

	Arrow(std::istream& is, PlayState* g);

	virtual ~Arrow() = default;

	bool hit(const Rectangle& other) override;

	// Anota que la flecha acaba de explotar un globo y devuelve cuantos
	// habia explotado antes.
	int registerPop() { return balloonsPopped++; }

	// Avisan al estado de que hay una flecha mas o una menos en vuelo,
	// tanto si se dispara como si se carga de una partida guardada.
	void onAddedToScene() override;
	void onRemoved() override;

	void save(std::ostream& os) const override;
};


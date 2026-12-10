#pragma once

#include "MobileObject.h"
#include "Animation.h"
#include "vector2D.h"
#include <iosfwd>

class Rectangle;
class Texture;
class PlayState;

class Balloon : public MobileObject
{
private:
	// Segundos que se muestra cada fotograma de la explosion
	static constexpr float EXPLOSION_FRAME_TIME = 0.1f;

	int color;
	int points;
	bool exploded = false;

	// Fotogramas de la explosion: son las columnas de la textura
	Animation explosion;

	bool updateExplosion(float delta);

public:
	Balloon(Texture* text, const Point2D<float>& pos, const Point2D<float>& dim, const Vector2D<float>& vel, PlayState* g, int c, int p);
	Balloon(std::istream& is, PlayState* g, int points);

	virtual ~Balloon() = default;

	bool hit(const Rectangle& other) override;
	void render() const override;
	void save(std::ostream& os) const override;

protected:
	bool specificUpdate(float delta) override;
};

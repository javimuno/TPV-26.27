#pragma once

#include "rectangle.h"
#include "texture.h"
#include "vector2D.h"

#include "MobileObject.h"

class PlayState;

class Arrow : public MobileObject
{
private:

	static constexpr float TIP_SIZE = 20.0f;
	static constexpr int BONUS_POINTS = 3;
	int balloonsHit;

public:
	//nuevo constructor
	Arrow(const Rectangle& rect, const Vector2D<>& vel,
		Texture* textArrow, PlayState* state);

	Arrow(std::istream& in, PlayState* state); // recupera una flecha del guardado
	
	~Arrow()override; //descuenta flecha en vuelo
	void render() const override;
	bool update(float delta) override; //mueve la flecha, comprueba impactos y devuelve false al salri
	void save(std::ostream& out) const override; //guarda la flecha y los globos que ha explotado
	
};


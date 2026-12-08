#pragma once

#include "MobileObject.h"
#include <ostream>

class Butterfly : public MobileObject
{

public:
	//nuevos consturctores
	Butterfly(PlayState* state, const Rectangle& rect,
		const Vector2D<>& velocity, Texture* texture);

	Butterfly(std::istream& in, PlayState* state); // recupera una mariposa del guardado

	void render() const override;
	bool update(float delta) override; //actualiza el movimient o caida, devuelve false cuando sale de pantalla
	bool hit(const Rectangle& tip)override;//primer impacto e inicia la caida luego update la va bajando
	void save(std::ostream& out) const override; //guarda si esta cayendo y en que punto esta la animacion
	

private:

	
	
	
	static constexpr float DIRECTION_CHANGE_INTERVAL = 1.5f;	
	static constexpr float FALL_SPEED = 100.0f;
	static constexpr int HIT_PENALTY = -10;
	static constexpr int FLAP_FRAMES = 10;
	static constexpr float FLAP_FRAME_TIME = 0.06f;
	static constexpr int LEFT_FLAP_ROW = 0;
	static constexpr int RIGHT_FLAP_ROW = 1;
	


	bool falling;
	float directionTimer;
	int animationRow;
	int col = 0;
	float flapTimer;	
	int animBack;

	void updateAnimation(float delta); //avanza el aleteo en funcion del tiempo acumulado
	void bounceAtEdges(); //rebota al llegar al borde invirtiendo sentido de movimiento
	


};


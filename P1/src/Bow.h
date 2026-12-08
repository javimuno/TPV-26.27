#pragma once

#include "rectangle.h"
#include "texture.h"
#include "SceneObject.h"
#include "EventHandler.h"

#include "vector2D.h"
#include <SDL3/SDL_events.h>


class PlayState;

class Bow : public SceneObject, public EventHandler
{

private:
	static constexpr float MOVE_SPEED = 250.0f;
	static constexpr float ARROW_SPEED = 400.0f;
	static constexpr float ARROW_WIDTH = 100.0f;
	static constexpr float ARROW_HEIGHT = 20.0f;
	static constexpr float ARROW_OVERLAP = 20.0f;

	
	Vector2D<> vel;	
	int numArrows;
	bool armed;

	void handleShooting(const SDL_Event& event); //reserva una flecha con <- y dispara con -> 

public:

	Bow(const Rectangle& rect, const Vector2D<>& vel,Texture* textBow, const int numArrows,
		const bool armed, PlayState* state);
	Bow(std::istream& in, PlayState* state); // recupera el arco del guardado

	void render() const override;
	bool update(float delta) override; //mueve el arco dentro de la ventana arriba y abajo
	void handleEvent(const SDL_Event& event) override;//lee las teclas de movimiento y delega disparo
	bool hasArrows() const;//devuelve true si hay municion o una flecha todavia armada
	void save(std::ostream& out) const override;//guarda rect,vel,muncion y armed
	void stopMoving(); // detiene el arco al entrar en pausa
	
};


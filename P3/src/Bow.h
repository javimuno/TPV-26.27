#pragma once
#include "SceneObject.h"
#include "rectangle.h"
#include "texture.h"

#include "vector2D.h"
#include "EventHandler.h"
#include <iosfwd>

class Game;
class Rectangle;
class PlayState;

class Bow : public SceneObject, public EventHandler
{
private:
	Vector2D<float> velocity = {0, 0};

	bool isLoaded;

	void loadArrow();
	void shootArrow();
	void handleKeyDown(SDL_Keycode key);
	void handleKeyUp(SDL_Keycode key);

public:

	Bow(Texture* text, const Point2D<float>& pos, const Vector2D<float>& dim, PlayState* game);
	Bow(std::istream& is, PlayState* game);

	// Se registra en el estado como arco del jugador y como oyente de
	// eventos al entrar en la escena, y se da de baja al salir.
	void onAddedToScene() override;
	void onRemoved() override;

	// Detiene el movimiento (por ejemplo, al pausar con una tecla pulsada)
	void stop() { velocity = { 0.0f, 0.0f }; }

	void save(std::ostream& os) const override;
	bool hit(const Rectangle& other) override;
	void render() const override;
	bool update(float delta) override;
	void handleEvent(const SDL_Event& event) override;
};


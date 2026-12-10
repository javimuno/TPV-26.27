#include "Bow.h"
#include "game.h"
#include "rectangle.h"

#include <iostream>

Bow::Bow(Texture* text, const Point2D<float>& pos, const Vector2D<float>& dim, Game* game) 
	: SceneObject(game, text, pos, dim),
    isLoaded(false)
{
}

bool Bow::hit(const Rectangle& other)
{
    return false;
}

void Bow::render() const
{
	if(isLoaded){
		texture->renderFrame(rect->to_sdl(), 0, 0);
	}
	else {
		texture->renderFrame(rect->to_sdl(), 0, 1);
	}
}

bool Bow::update(float delta)
{
	rect->move(velocity * delta);

	const float y = rect->getTopLeftCorner().getY();
	const float limitY = Game::WINDOW_HEIGHT - rect->getHeight();

	if (y < 0.0f) {
		rect->move({ 0.0f, -y });
	}
	else if (y > limitY) {
		rect->move({ 0.0f, limitY - y });
	}

	return true;
}


void Bow::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN)
	{
		if (event.key.key == SDLK_LEFT)
			loadArrow();
		else if (event.key.key == SDLK_RIGHT)
			shootArrow();
		else
			handleKeyDown(event.key.key);
	}
	else if (event.type == SDL_EVENT_KEY_UP)
	{
		handleKeyUp(event.key.key);
	}
}

void Bow::loadArrow()
{
	if (game->getArrows() > 0 && !isLoaded)
		isLoaded = true;
}

void Bow::shootArrow()
{
	if (isLoaded)
	{
		const float x = rect->getTopLeftCorner().getX();

		const float y = rect->getTopLeftCorner().getY()
			+ rect->getHeight() / 2.0f - 6.0f;

		game->addArrow({ x, y }, { 190.0f, 0.0f });

		game->updateNumArrows();

		isLoaded = false;
	}
}

void Bow::handleKeyDown(SDL_Keycode key)
{
	if (key == SDLK_UP)
		velocity = { 0.0f, -200.0f };
	else if (key == SDLK_DOWN)
		velocity = { 0.0f, 200.0f };
}

void Bow::handleKeyUp(SDL_Keycode key)
{
	if (key == SDLK_UP && velocity.getY() < 0.0f)
		velocity = { 0.0f, 0.0f };
	else if (key == SDLK_DOWN && velocity.getY() > 0.0f)
		velocity = { 0.0f, 0.0f };
}

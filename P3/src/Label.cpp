#include "Label.h"

Label::Label(GameState* game, Texture* texture, float x, float y, float scale)
    : GameObject(game)
    , texture(texture)
{
    destRect.x = x;
    destRect.y = y;
    destRect.w = texture->getFrameWidth() * scale;
    destRect.h = texture->getFrameHeight() * scale;
}

Label::Label(GameState* game, Texture* texture, float x, float y, float width, float height)
    : GameObject(game)
    , texture(texture)
    , destRect{ x, y, width, height }
{
}

bool Label::update(float dt)
{
    return true;
}

void Label::render() const
{
    texture->render(destRect);
}

void Label::setPosition(float x, float y)
{
    destRect.x = x;
    destRect.y = y;
}

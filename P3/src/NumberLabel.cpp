#include "NumberLabel.h"

#include <string>

#include "texture.h"

NumberLabel::NumberLabel(GameState* game, Texture* digits, int value, float x, float y)
    : GameObject(game), digits(digits), value(value), x(x), y(y)
{
}

bool NumberLabel::update(float dt)
{
    return true;
}

void NumberLabel::render() const
{
    renderNumber(digits, value, x, y);
}

void NumberLabel::renderNumber(const Texture* digits, int value, float x, float y)
{
    const float digitWidth = static_cast<float>(digits->getFrameWidth());
    const float digitHeight = static_cast<float>(digits->getFrameHeight());

    for (char digit : std::to_string(value))
    {
        const SDL_FRect dest = { x, y, digitWidth, digitHeight };

        digits->renderFrame(dest, 0, digit - '0');

        x += digitWidth;
    }
}

float NumberLabel::width(const Texture* digits, int value)
{
    return static_cast<float>(digits->getFrameWidth())
        * std::to_string(value).length();
}

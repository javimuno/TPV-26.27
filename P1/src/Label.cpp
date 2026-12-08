#include "Label.h"
#include "texture.h"

Label::Label(GameState* state, const Rectangle& rect, Texture* texture)
    : GameObject(state), rect(rect), texture(texture)
{}

void Label::render() const
{
    texture->render(rect.to_sdl());
}

bool Label::update(float)
{
    // una etiqueta permanece hasta que se destruye su estado
    return true;
}

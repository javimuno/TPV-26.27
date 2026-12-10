#include "EndState.h"

#include <algorithm>

#include "game.h"
#include "texture.h"
#include "Label.h"
#include "NumberLabel.h"
#include "MainMenuState.h"

EndState::EndState(Game* game, int level, int score, SDL_Color backgroundColor)
    : GameState(game)
{
    // Conservar el color del ultimo nivel
    setBackgroundColor(
        backgroundColor.r,
        backgroundColor.g,
        backgroundColor.b
    );

    float y = FIRST_ROW_Y;

    y = addInfoRow(game->getTexture(Game::NIVEL), level, y);
    y = addInfoRow(game->getTexture(Game::PUNTUACION), score, y);
    y += BUTTONS_GAP - ROW_GAP;

    Texture* menuTexture = game->getTexture(Game::VOLVER_AL_MENU);

    addButton(menuTexture, y, [this]() {
        getGame()->replaceState(new MainMenuState(getGame()));
        });
    y += menuTexture->getFrameHeight() + BUTTONS_GAP;

    addButton(game->getTexture(Game::SALIR), y, [this]() {
        getGame()->quit();
        });
}

float EndState::addInfoRow(Texture* label, int value, float y)
{
    Texture* digits = getGame()->getTexture(Game::DIGITS);

    const float labelWidth = static_cast<float>(label->getFrameWidth());
    const float labelHeight = static_cast<float>(label->getFrameHeight());
    const float digitsHeight = static_cast<float>(digits->getFrameHeight());
    const float rowHeight = std::max(labelHeight, digitsHeight);

    // Centrar horizontalmente el conjunto etiqueta + numero
    const float rowWidth = labelWidth + LABEL_GAP
        + NumberLabel::width(digits, value);
    const float x = (Game::WINDOW_WIDTH - rowWidth) / 2.0f;

    // Centrar verticalmente ambos elementos dentro de la fila
    addObject(new Label(this, label, x, y + (rowHeight - labelHeight) / 2.0f));
    addObject(new NumberLabel(
        this,
        digits,
        value,
        x + labelWidth + LABEL_GAP,
        y + (rowHeight - digitsHeight) / 2.0f
    ));

    return y + rowHeight + ROW_GAP;
}

void EndState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    renderBackground();

    GameState::render();

    SDL_RenderPresent(renderer);
}

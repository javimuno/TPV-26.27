
#include "InfoBar.h"

#include "game.h"
#include "GameState.h"
#include "PlayState.h"
#include "NumberLabel.h"
#include "texture.h"


void InfoBar::renderArrows() const
{
    // Obtener el estado de juego actual
    PlayState* state = static_cast<PlayState*>(game);

    // Obtener la textura de las flechas
    Texture* arrowTexture = game->getGame()->getTexture(Game::ARROW);

    // Dimensiones de cada flecha
    float arrowWidth = arrowTexture->getFrameWidth() * 0.10f;
    float arrowHeight = arrowTexture->getFrameHeight() * 0.10f;

    // Posición inicial en la esquina superior izquierda
    float xA = POS_ARROWS_INI_X;

    // Separación entre flechas
    float spacing = 10.0f;

    // Dibujar tantas flechas como queden
    for (int i = 0; i < state->getArrows(); i++) {
        SDL_FRect dest = {
            xA,
            POS_ARROWS_INI_Y,
            arrowWidth,
            arrowHeight
        };

        arrowTexture->render(dest, -90.0);

        xA += arrowHeight + spacing;
    }
}

void InfoBar::renderScore() const
{
    // Obtener el estado de juego actual
    PlayState* state = static_cast<PlayState*>(game);

    Texture* digits = game->getGame()->getTexture(Game::DIGITS);
    const int score = state->getScore();

    // Alinear la puntuacion a la derecha
    const float x = Game::WINDOW_WIDTH - MARGIN_DIGITS
        - NumberLabel::width(digits, score);

    NumberLabel::renderNumber(digits, score, x, MARGIN_DIGITS);
}

InfoBar::InfoBar(GameState* game)
    : GameObject(game) {
}

bool InfoBar::update(float dt)
{
    return true;
}

void InfoBar::render() const
{
    renderArrows();
    renderScore();
}

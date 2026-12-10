#pragma once

#include <SDL3/SDL.h>
#include "GameObject.h"

class GameState;

class InfoBar: public GameObject {
    static constexpr float POS_ARROWS_INI_X = 5.0f;
    static constexpr float POS_ARROWS_INI_Y = 20.0f;
    static constexpr float MARGIN_DIGITS = 10.0f;

private: 
    void renderArrows() const;
    void renderScore() const;

public:
    InfoBar(GameState* g);

    bool update(float dt) override;
    void render() const override;
};


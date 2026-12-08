#pragma once

class GameState;

class GameObject
{
private:
    GameState* state; // estado al que pertenece el objeto

protected:
    explicit GameObject(GameState* state)
        : state(state)
    {}

    GameState* getState() const
    {
        return state;
    }

public:
    virtual ~GameObject() = default; // permite borrar el objeto desde su clase base

    virtual void render() const = 0;
    virtual bool update(float delta) = 0; // devuelve false cuando el estado debe borrarlo
};

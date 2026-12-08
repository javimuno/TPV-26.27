#pragma once

#include "GameObject.h"
#include "rectangle.h"
#include "GameError.h"
#include "PlayState.h"

#include <istream>
#include <cmath>
#include <list>


class Texture;

class SceneObject : public GameObject
{
private:
    Rectangle rect;
    Texture* texture;
    std::list<SceneObject*>::iterator listIterator; // posición del objeto en la lista de colisiones
    bool inSceneList; // indica si el objeto ya está añadido a esa lista

protected:
    SceneObject(PlayState* state, const Rectangle& rect, Texture* texture)
        : GameObject(state),
        rect(rect),
        texture(texture),
        listIterator(),
        inSceneList(false)
    {}

    // recupera rectángulo y textura recibida
    SceneObject(PlayState* state, std::istream& in, Texture* texture)
        : SceneObject(state, readRectangle(in), texture)
    {
    }

    // recupera el estado de la partida al que pertenece este objeto
    PlayState* getState() const
    {
        return static_cast<PlayState*>(GameObject::getState());
    }

    const Rectangle& getRect() const { return rect; }
    Texture* getTexture() const { return texture; }

    void move(const Vector2D<>& displacement)
    {
        rect.move(displacement);
    }

    
    static Rectangle readRectangle(std::istream& in) {//carga rectangulo del objeto, lee posicion y valida dimensiones
        float x, y, width, height;

        if (!(in >> x >> y >> width >> height) || width <= 0.0f || height <= 0.0f) {
            throw GameError("Rectangulo con algun parametro no valido");
        }

        return Rectangle({ x,y }, width, height);
    }

public:
    virtual bool hit(const Rectangle&) { return false; } //por defecto el objeto no recibe impactos
    virtual void save(std::ostream& out) const { //escribe posicon y tamaño del objeto
        out << rect.getTopLeftCorner().getX() << ' '
            << rect.getTopLeftCorner().getY() << ' '
            << rect.getWidth() << ' '
            << rect.getHeight();
    }

    // donde se ha añadido este objeto
    void setListIterator(std::list<SceneObject*>::iterator it)
    {
        listIterator = it;
        inSceneList = true;
    }

    ~SceneObject() override
    {
        // al destruirse, se retira de la lista de colisiones
        if (inSceneList) {
            getState()->removeObject(listIterator);
        }
    }
};



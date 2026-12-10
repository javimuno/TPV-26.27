#pragma once
#include "GameObject.h"
#include "texture.h"
#include "vector2D.h"
#include "rectangle.h"
#include <iosfwd>
#include <list>

class Rectangle;
class Game;
class PlayState;

class SceneObject : public GameObject {
public:
    SceneObject(PlayState* game, Texture* tex, const Point2D<float>& pos, const Vector2D<float>& dim);

    SceneObject(std::istream& is, PlayState* game, Texture* tex);

    virtual ~SceneObject() override;

    virtual void render() const override;

    virtual bool hit(const Rectangle& other) = 0;


    virtual void save(std::ostream& os) const;

    // Lo llama PlayState justo despues de anadir el objeto a la escena.
    // Las subclases pueden sobrescribirlo para avisar al estado.
    virtual void onAddedToScene() {}

    // Se da de baja de la lista de objetos de la escena de PlayState.
    // Las subclases que lo sobrescriban deben llamar a esta version.
    void onRemoved() override;

    // Posicion de este objeto en la lista sceneObjects de PlayState.
    using SceneIterator = std::list<SceneObject*>::iterator;

    // Lo fija PlayState::addObject; permite borrarlo de la lista en O(1).
    void setSceneIterator(SceneIterator it) { sceneIterator = it; }
    SceneIterator getSceneIterator() const { return sceneIterator; }

protected:
    Texture* texture = nullptr;
    Point2D<float> position;
    Vector2D<float> dimension;

    Rectangle* rect = nullptr;

    PlayState* getState() const;

private:
    SceneIterator sceneIterator;
};

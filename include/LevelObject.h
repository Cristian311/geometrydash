#pragma once
#include "SFML/Graphics.hpp"
#include <RenderObject.h>
#include <Grid.h>
class LevelObject
{
protected:
    sf::Vector2f gridPosition{0.f, 0.f};
    sf::Vector2f initialPosition{0.f, 0.f};
    float scale = 1.f;
    sf::Angle rotation = sf::degrees(0.f);

public:
    LevelObject(sf::Vector2f gridPosition = {0.f, 0.f},
                float scale = 1.f,
                sf::Angle rotation = sf::degrees(0.f))
        : gridPosition(gridPosition), initialPosition(gridPosition), scale(scale), rotation(rotation) {}

    virtual ~LevelObject() = default;

    virtual RenderObject& getShape() = 0;
    virtual const RenderObject& getShape() const = 0;
    
    virtual void update(const float deltaSeconds, const float speedPixelsPerSecond, const float cameraGridX, const Grid& grid) {}
    virtual void reset() {}
    sf::Vector2f getGridPosition() const { return gridPosition; }
    void setGridPosition(sf::Vector2f pos) { gridPosition = pos; }

    float getScale() const { return scale; }
    void setScale(float s) { scale = s; }

    sf::Angle getRotation() const { return rotation; }
    void setRotation(sf::Angle rot) { rotation = rot; }
};

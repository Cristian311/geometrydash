#pragma once

#include <ostream>
#include <LevelObject.h>
#include <VertexArrayRenderObject.h>

class Obstacle : public LevelObject {
private:
    VertexArrayRenderObject shape;
    float width;
    float height;
    sf::Vector2f initialPosition;

public:
    Obstacle(sf::Vector2f position, float width, float height,
             sf::Vector2f gridPosition = {0.f, 0.f},
             float scale = 1.f,
             sf::Angle rotation = sf::degrees(0.f));
    Obstacle(const Obstacle& other) = default;
    Obstacle& operator=(const Obstacle& other) = default;

    void update(float deltaSeconds, float windowWidth, float groundY, const float speedPixelsPerSecond) override;
    void reset() override;
    sf::FloatRect getBounds() const { return {shape.getPosition(), {width, height}}; }

    VertexArrayRenderObject& getShape() override { return shape; }
    const VertexArrayRenderObject& getShape() const override { return shape; }
    friend std::ostream& operator<<(std::ostream& os, const Obstacle& obstacle);
};

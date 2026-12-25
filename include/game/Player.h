#pragma once

#include <ostream>
#include "render/RectangleRenderObject.h"
#include "game/Grid.h"
class Obstacle;

class Player {
private:
    Grid grid;
    RectangleRenderObject shape;
    sf::Vector2f startPosition{0.f, 0.f};
    sf::Vector2f gridPosition{0.f, 0.f};
    float verticalSpeed = 0.f;
    bool onGround = true;

public:
    explicit Player(sf::Color color = sf::Color::Green);

    void setPosition(const sf::Vector2f& position);
    void jump();
    void update(float deltaSeconds);
    void reset();
    bool collidesWith(const Obstacle& obstacle) const;

    sf::Vector2f getGridPosition() const { return gridPosition; }
    RectangleRenderObject& getShape() { return shape; }
    const RectangleRenderObject& getShape() const { return shape; }
    friend std::ostream& operator<<(std::ostream& os, const Player& player);
};

#pragma once

#include <ostream>
#include "render/RectangleRenderObject.h"
#include "game/Grid.h"
class Obstacle;

class Player {
private:
    RectangleRenderObject shape;
    sf::Vector2f startPosition{0.f, 0.f};
    sf::Vector2f gridPosition{0.f, 0.f};
    float verticalSpeed = 0.f;
    bool onGround = true;

    explicit Player(sf::Color color = sf::Color::Green);

public:
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    static Player& getInstance() {
        static Player instance;
        return instance;
    }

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

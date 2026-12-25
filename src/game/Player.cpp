#include "game/Player.h"
#include "game/Obstacle.h"

Player::Player(sf::Color color)
    : shape({Grid::getInstance().getCellWidth(), Grid::getInstance().getCellHeight()}, color) {
}

void Player::setPosition(const sf::Vector2f& gridPos) {
    startPosition = gridPos;
    gridPosition = gridPos;
    shape.setPosition(Grid::getInstance().gridToScreen(gridPosition, 0.f));
}

void Player::jump() {
    if (onGround) {
        verticalSpeed = 650.f / Grid::getInstance().getCellHeight();
        onGround = false;
    }
}

void Player::update(float deltaSeconds) {
    const float gravity = 1400.f / Grid::getInstance().getCellHeight();
    verticalSpeed -= gravity * deltaSeconds;
    gridPosition.y += verticalSpeed * deltaSeconds;

    if (gridPosition.y <= 0.f) {
        gridPosition.y = 0.f;
        verticalSpeed = 0.f;
        onGround = true;
    }

    shape.setPosition(Grid::getInstance().gridToScreen(gridPosition, 0.f));
}

void Player::reset() {
    gridPosition = startPosition;
    verticalSpeed = 0.f;
    onGround = true;
    shape.setPosition(Grid::getInstance().gridToScreen(gridPosition, 0.f));
}

bool Player::collidesWith(const Obstacle& obstacle) const {
    const sf::FloatRect playerBounds{shape.getPosition(), shape.getSize()};
    return playerBounds.findIntersection(obstacle.getBounds()).has_value();
}

std::ostream& operator<<(std::ostream& os, const Player& player) {
    os << "Player{" << player.shape << "}";
    return os;
}

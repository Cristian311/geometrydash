#include "Obstacle.h"

Obstacle::Obstacle(sf::Vector2f position, float width, float height,
                   sf::Vector2f gridPosition, float scale, sf::Angle rotation)
    : LevelObject(gridPosition, scale, rotation),
      shape(
        sf::PrimitiveType::Triangles,
        {
            sf::Vertex{{width / 2.f, 0.f}, sf::Color::Red},
            sf::Vertex{{width, height}, sf::Color::Red},
            sf::Vertex{{0.f, height}, sf::Color::Red}
        }
      ),
      width(width),
      height(height),
      initialPosition(position) {
    shape.setPosition(position);
}

constexpr float GridSize = 64.f;
void Obstacle::update(float deltaSeconds, float windowWidth, float groundY, const float speedPixelsPerSecond) {
    shape.move({-speedPixelsPerSecond * deltaSeconds, 0.f});

    if (shape.getPosition().x + width < 0.f) {
        shape.setPosition({windowWidth, groundY - height});
    }
    
    gridPosition = sf::Vector2f(shape.getPosition().x / GridSize, shape.getPosition().y / GridSize );
}

void Obstacle::reset() {
    shape.setPosition(initialPosition);
}

std::ostream& operator<<(std::ostream& os, const Obstacle& obstacle) {
    os << "Obstacle{"
       << obstacle.shape
       << "size: " << obstacle.width << " x " << obstacle.height << "}";
    return os;
}

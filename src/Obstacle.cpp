#include "Obstacle.h"
#include "Grid.h"
Obstacle::Obstacle(sf::Vector2f gridPosition, float width, float height,
                    float scale, sf::Angle rotation)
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
      height(height) {}

void Obstacle::update(const float deltaSeconds, const float speedPixelsPerSecond, const float cameraGridX, const Grid& grid) {
    shape.setPosition(grid.gridToScreen(gridPosition, cameraGridX));
}

void Obstacle::reset() {
    
}

std::ostream& operator<<(std::ostream& os, const Obstacle& obstacle) {
    os << "Obstacle{"
       << obstacle.shape
       << "size: " << obstacle.width << " x " << obstacle.height << "}";
    return os;
}

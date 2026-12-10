#pragma once

#include <SFML/System/Vector2.hpp>

class Grid {
private:
    float cellWidth;
    float cellHeight;
    float groundY;

public:
    explicit Grid(float cellWidth = 64.f,
                  float cellHeight = 64.f,
                  float screenHeight = 600.f,
                  int groundRowFromBottom = 2)
        : cellWidth(cellWidth),
          cellHeight(cellHeight),
          groundY(screenHeight - static_cast<float>(groundRowFromBottom) * cellHeight) {}

    float getCellWidth() const { return cellWidth; }
    float getCellHeight() const { return cellHeight; }
    float getGroundY() const { return groundY; }

    sf::Vector2f gridToScreen(sf::Vector2f gridPos, float cameraGridX) const {
        return {
            (gridPos.x - cameraGridX) * cellWidth,
            groundY - (gridPos.y + 1.f) * cellHeight
        };
    }
    sf::Vector2f gridToScreen(sf::Vector2f gridPos) const {
        return {
            gridPos.x * cellWidth,
            gridPos.y * cellHeight
        };
    }
};

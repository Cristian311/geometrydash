#pragma once

#include <ostream>
#include <LevelObject.h>
#include <RectangleRenderObject.h>

class Block : public LevelObject {
private:
    RectangleRenderObject shape;

public:
    Block(sf::Vector2f gridPosition = {0.f, 0.f},
          sf::Vector2f size = {64.f, 64.f},
          sf::Color color = sf::Color::White,
          float scale = 1.f,
          sf::Angle rotation = sf::degrees(0.f));
    Block(const Block& other) = default;
    Block& operator=(const Block& other) = default;

    sf::FloatRect getBounds() const { return {shape.getPosition(), shape.getSize()}; }
    void update(const float deltaSeconds, const float speedPixelsPerSecond, const float cameraGridX, const Grid& grid) override;
    void reset() { return;}
    RectangleRenderObject& getShape() override { return shape; }
    const RectangleRenderObject& getShape() const override { return shape; }
    friend std::ostream& operator<<(std::ostream& os, const Block& block);
};

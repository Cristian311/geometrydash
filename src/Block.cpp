#include "Block.h"

Block::Block(sf::Vector2f gridPosition, sf::Vector2f size, sf::Color color,
             float scale, sf::Angle rotation)
    : LevelObject(gridPosition, scale, rotation),
      shape(size, color) {}

std::ostream& operator<<(std::ostream& os, const Block& block) {
    os << "Block{" << block.shape << "}";
    return os;
}

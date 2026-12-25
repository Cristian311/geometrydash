#pragma once

#include <ostream>
#include <SFML/Graphics.hpp>
#include "render/RenderObject.h"

class RectangleRenderObject : public RenderObject {
private:
    sf::RectangleShape rectangle;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

public:
    explicit RectangleRenderObject(sf::Vector2f size = {64.f, 40.f}, sf::Color color = sf::Color::White);

    sf::Vector2f getSize() const { return rectangle.getSize(); }
    friend std::ostream& operator<<(std::ostream& os, const RectangleRenderObject& object);
};
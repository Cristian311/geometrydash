#pragma once

#include <ostream>
#include <SFML/Graphics.hpp>
#include <RenderObject.h>

class TextRenderObject : public RenderObject {
private:
    sf::Font font;
    sf::Text text;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

public:
    TextRenderObject(const sf::Font& font, const std::string& text);
    friend std::ostream& operator<<(std::ostream& os, const TextRenderObject& object);
};
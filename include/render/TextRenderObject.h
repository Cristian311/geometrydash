#pragma once

#include <ostream>
#include <SFML/Graphics.hpp>

#include "render/RenderObject.h"
#include "game/ResourceManager.h"
class TextRenderObject : public RenderObject {
private:
    sf::Text text;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

public:
    TextRenderObject(const std::string& text);
    friend std::ostream& operator<<(std::ostream& os, const TextRenderObject& object);
};
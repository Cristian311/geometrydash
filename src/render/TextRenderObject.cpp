#include "render/TextRenderObject.h"

TextRenderObject::TextRenderObject( const std::string& textString)
    : text(ResourceManager::getInstance().getFont(), textString) {
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.position + bounds.size * 0.5f);
}

void TextRenderObject::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    states.transform *= getTransform();
    target.draw(text, states);
}

std::ostream& operator<<(std::ostream& os, const TextRenderObject& object) {
    os << "TextRenderObject{"
       << static_cast<const RenderObject&>(object)
       << "}";
    return os;
}

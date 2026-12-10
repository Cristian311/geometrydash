#include "TextRenderObject.h"

TextRenderObject::TextRenderObject(const sf::Font& font, const std::string& textString)
    : font(font), text(this->font, textString) {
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

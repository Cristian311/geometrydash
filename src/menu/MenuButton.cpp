#include "menu/MenuButton.h"

void MenuButton::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    states.transform *= getTransform();
    target.draw(rectangleObject, states);
    target.draw(textObject, states);
}

const bool MenuButton::isButtonHovered(const sf::Vector2i& mousePos) const {
    sf::Vector2f menuButtonPos = this->getPosition();
    sf::Vector2f menuButtonSize = rectangleObject.getSize();
    if(mousePos.x < menuButtonPos.x || mousePos.x > menuButtonPos.x + menuButtonSize.x)
        return false;
    if(mousePos.y < menuButtonPos.y || mousePos.y > menuButtonPos.y + menuButtonSize.y)
        return false;
    return true;
}

std::ostream& operator<<(std::ostream& os, const MenuButton& button) {
    os << "MenuButton{"
       << static_cast<const RenderObject&>(button)
       << " text: \"" << button.buttonString << "\""
       << ", " << button.rectangleObject
       << ", " << button.textObject << "}";
    return os;
}

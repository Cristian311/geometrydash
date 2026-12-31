#include "menu/Menu.h"

Menu::Menu() {

}

void Menu::update() {

}

void Menu::draw(sf::RenderTarget& target) const {
    for (const auto& button : menuButtons) {
        target.draw(button);
    }
}

std::ostream& operator<<(std::ostream& os, const Menu& menu) {
    os << "Menu{isActive: " << (menu.isActive ? "true" : "false")
       << ", buttons: " << menu.menuButtons.size() << " [";
    for (std::size_t i = 0; i < menu.menuButtons.size(); ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << menu.menuButtons[i];
    }
    os << "]}";
    return os;
}

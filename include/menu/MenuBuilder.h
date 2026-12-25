#pragma once

#include "menu/Menu.h"
#include "menu/MenuButton.h"

class MenuBuilder {
private:
    Menu menu;
public:
    MenuBuilder& addButton(const std::string& buttonString,
                       const sf::Vector2f position,
                       const sf::Vector2f size,
                       std::function<void()> onClick = nullptr) {
    MenuButton button(buttonString, size);
    button.setPosition(position);
    if (onClick) {
        button.setOnClick(onClick);
    }
    menu.addMenuButton(button);
    return *this;
}
    Menu build() {
        return menu;
    }
};
#pragma once

#include "menu/Menu.h"
#include "game/Grid.h"
#include <iostream>
#include <optional>
#include <vector>

class MenuHandler {
private:
    sf::RenderWindow* window;
    sf::Font font;
    Menu* activeMenu = nullptr;
    Menu mainMenu;
    std::vector<Menu> menus;

public:
    explicit MenuHandler(sf::RenderWindow& window);
    MenuHandler() = default;
    Menu* getActiveMenu() const {return activeMenu;}
    void setActiveMenu(const Menu menu);
    void update();
    void handleEvents(const std::optional<sf::Event>& event);
    friend std::ostream& operator<<(std::ostream& os, const MenuHandler& handler);
};

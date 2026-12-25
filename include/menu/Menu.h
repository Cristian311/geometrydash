#pragma once

#include "menu/MenuButton.h"
#include <iostream>
#include <vector>

enum class MenuType {
    Main_Menu,
    Pause,
    Levels,
    Customize,
    Settings,
};
class Menu {
private:
    sf::RenderWindow* window = nullptr;
    std::vector<MenuButton> menuButtons;
    bool isActive = false;

public:
    Menu();
    void addMenuButton(const MenuButton& menuButton) {menuButtons.push_back(menuButton);}
    void setIsActive(bool state) {isActive = state;}
    bool getIsActive() const {return isActive;}
    void update();
    std::vector<MenuButton>& getMenuButtons() {return menuButtons;}
    friend std::ostream& operator<<(std::ostream& os, const Menu& menu);
};

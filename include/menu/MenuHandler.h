#pragma once

#include "menu/Menu.h"
#include "menu/MenuFactory.h"
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

class MenuHandler {
private:
    sf::RenderWindow* window = nullptr;
    Menu* activeMenu = nullptr;
    Menu mainMenu;
    Menu levelsMenu;

public:
    explicit MenuHandler(sf::RenderWindow& window);
    MenuHandler() = default;

    void setupMainMenu(std::function<void(MenuAction)> onAction);
    void setupLevelsMenu(const std::vector<std::string>& levelNames,
                         std::function<void(std::size_t)> onLevelSelect,
                         std::function<void(MenuAction)> onAction);

    void showMainMenu();
    void showLevelsMenu();
    void clearActiveMenu();

    Menu* getActiveMenu() const {return activeMenu;}
    void update();
    void draw(sf::RenderTarget& target) const;
    void handleEvents(const std::optional<sf::Event>& event);

    friend std::ostream& operator<<(std::ostream& os, const MenuHandler& handler);
};

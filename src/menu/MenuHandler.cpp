#include "menu/MenuHandler.h"

MenuHandler::MenuHandler(sf::RenderWindow& renderWindow) : window(&renderWindow) {
}

void MenuHandler::setupMainMenu(std::function<void(MenuAction)> onAction) {
    if (!window) {
        return;
    }
    mainMenu = MenuFactory::createMenu(MenuType::Main_Menu, window->getSize(), onAction);
    activeMenu = &mainMenu;
}

void MenuHandler::setupLevelsMenu(const std::vector<std::string>& levelNames,
                                  std::function<void(std::size_t)> onLevelSelect,
                                  std::function<void(MenuAction)> onAction) {
    if (!window) {
        return;
    }
    levelsMenu = MenuFactory::createLevelsMenu(window->getSize(), levelNames, onLevelSelect, onAction);
}

void MenuHandler::showMainMenu() {
    activeMenu = &mainMenu;
}

void MenuHandler::showLevelsMenu() {
    activeMenu = &levelsMenu;
}

void MenuHandler::clearActiveMenu() {
    activeMenu = nullptr;
}

void MenuHandler::handleEvents(const std::optional<sf::Event>& event) {
    if (!activeMenu) {
        return;
    }

    if (const auto* lmbPressed = event->getIf<sf::Event::MouseButtonPressed>();
        lmbPressed && lmbPressed->button == sf::Mouse::Button::Left) {
        for (const MenuButton& button : activeMenu->getMenuButtons()) {
            if (button.isButtonHovered(lmbPressed->position)) {
                button.click();
                break;
            }
        }
    }
}

void MenuHandler::update() {
    if (activeMenu) {
        activeMenu->update();
    }
}

void MenuHandler::draw(sf::RenderTarget& target) const {
    if (activeMenu) {
        activeMenu->draw(target);
    }
}

std::ostream& operator<<(std::ostream& os, const MenuHandler& handler) {
    os << "MenuHandler{activeMenu: ";
    if (handler.activeMenu) {
        os << *handler.activeMenu;
    } else {
        os << "nullptr";
    }
    os << ", mainMenu: " << handler.mainMenu
       << ", levelsMenu: " << handler.levelsMenu << "}";
    return os;
}

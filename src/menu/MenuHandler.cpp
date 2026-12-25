#include "menu/MenuHandler.h"

MenuHandler::MenuHandler(sf::RenderWindow& renderWindow) : window(&renderWindow) {
    // const float buttonX = static_cast<float>(renderWindow.getSize().x) * 0.5f - buttonSize.x * 0.5f;

    // MenuButton playButton(buttonSize, "Play");
    
    // playButton.setPosition({buttonX, 100.f});
    
    // MenuButton settingsButton(buttonSize, "Settings");
    // settingsButton.setPosition({buttonX, 200.f});

    // MenuButton exitButton(buttonSize, "Exit");
    // exitButton.setPosition({buttonX, 300.f});

    // mainMenu.addMenuButton(playButton);
    // mainMenu.addMenuButton(settingsButton);
    // mainMenu.addMenuButton(exitButton);
    // menus.push_back(mainMenu);

    mainMenu = MenuFactory::createMenu(MenuType::Main_Menu, renderWindow.getSize());
    activeMenu = &mainMenu;
}

void MenuHandler::handleEvents(const std::optional<sf::Event>& event) {
    if(!activeMenu) 
        return;

    if (const auto* lmbPressed = event->getIf<sf::Event::MouseButtonPressed>();
        lmbPressed && lmbPressed->button == sf::Mouse::Button::Left) {
        for(const MenuButton& button : activeMenu->getMenuButtons()){
            if(button.isButtonHovered(lmbPressed->position))
                button.click();
        }
    }
}

void MenuHandler::update() {
    
}

std::ostream& operator<<(std::ostream& os, const MenuHandler& handler) {
    os << "MenuHandler{menus: " << handler.menus.size()
       << ", activeMenu: ";
    if (handler.activeMenu) {
        os << *handler.activeMenu;
    } else {
        os << "nullptr";
    }
    os << ", mainMenu: " << handler.mainMenu << "}";
    return os;
}

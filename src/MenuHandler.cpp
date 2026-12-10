#include "MenuHandler.h"

void MenuButton::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    states.transform *= getTransform();
    target.draw(rectangleObject, states);
    target.draw(textObject, states);
}

Menu::Menu() {

}

void Menu::update() {

}

MenuHandler::MenuHandler(sf::Vector2u windowSize) {
    if (!font.openFromFile("textures/pusab/PUSAB___.otf")) {
        std::cerr << "Nu s-a putut incarca fontul!\n";
    }
    const sf::Vector2f buttonSize{200.f, 60.f};
    const float buttonX = static_cast<float>(windowSize.x) * 0.5f - buttonSize.x * 0.5f;

    MenuButton playButton(font, buttonSize, "Play");
    MenuButton settingsButton(font, buttonSize, "Settings");
    MenuButton exitButton(font, buttonSize, "Exit");
    playButton.setPosition({buttonX, 100.f});
    settingsButton.setPosition({buttonX, 200.f});
    exitButton.setPosition({buttonX, 300.f});
    mainMenu.addMenuButton(playButton);
    mainMenu.addMenuButton(settingsButton);
    mainMenu.addMenuButton(exitButton);
    menus.push_back(mainMenu);
    activeMenu = &mainMenu;
}

void MenuHandler::update() {
    
}

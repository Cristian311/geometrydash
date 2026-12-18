#pragma once

#include <TextRenderObject.h>
#include <RectangleRenderObject.h>
#include <Grid.h>
#include <iostream>
#include <functional>
#include <vector>

class MenuButton : public RenderObject{
private:
    std::string buttonString;
    TextRenderObject textObject;

    sf::Color color = sf::Color::Green;
    RectangleRenderObject rectangleObject;

    std::function<void()> onClick;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
public:
    MenuButton(const sf::Font& font, sf::Vector2f size, const std::string& buttonString)
    : textObject(font, buttonString), rectangleObject(size, color) {
        textObject.setPosition(size * 0.5f);
    }
    void setColor(const sf::Color& color) {this->color = color;}
    void setButtonString(const std::string& text) {buttonString = text;}
    void setOnClick(std::function<void()> cb) {onClick = cb;}
    void click() const {if (onClick) onClick();}
};

class Menu {
private:
    std::vector<MenuButton> menuButtons;
    bool isActive = false;

public:
    Menu();
    void addMenuButton(const MenuButton& menuButton) {menuButtons.push_back(menuButton);}
    void setIsActive(bool state) {isActive = state;}
    bool getIsActive() const {return isActive;}
    void update();
    std::vector<MenuButton>& getRenderObjects() {return menuButtons;}
};

class MenuHandler {
private:
    sf::Font font;
    Menu* activeMenu = nullptr;
    Menu mainMenu;
    std::vector<Menu> menus;
public:
    explicit MenuHandler(sf::Vector2u windowSize);
    MenuHandler() = default;
    Menu* getActiveMenu() const {return activeMenu;}
    void setActiveMenu(const Menu menu);
    void update();
};
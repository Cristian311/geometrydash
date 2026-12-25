#pragma once

#include "render/TextRenderObject.h"
#include "render/RectangleRenderObject.h"
#include <iostream>
#include <functional>
#include <string>

class MenuButton : public RenderObject {
private:
    std::string buttonString;
    TextRenderObject textObject;

    sf::Color color = sf::Color::Green;
    RectangleRenderObject rectangleObject;

    std::function<void()> onClick = [this]() {
        std::cout << this << std::endl;
    };
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
public:
    MenuButton(const sf::Font& font, sf::Vector2f size, const std::string& buttonString)
    : buttonString(buttonString), textObject(font, buttonString), rectangleObject(size, color) {
        textObject.setPosition(size * 0.5f);
    }
    void setColor(const sf::Color& color) {this->color = color;}
    void setButtonString(const std::string& text) {buttonString = text;}
    void setOnClick(std::function<void()> cb) {onClick = cb;}
    void click() const {if (onClick) onClick();}
    const bool isButtonHovered(const sf::Vector2i& mousePos) const;
    friend std::ostream& operator<<(std::ostream& os, const MenuButton& button);
};

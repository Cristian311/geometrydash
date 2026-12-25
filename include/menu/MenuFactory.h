#pragma once

#include "menu/Menu.h"
#include "menu/MenuBuilder.h"
#include <iostream>

class MenuFactory {
public:
    static Menu createMenu(MenuType type, const sf::Vector2u& windowSize) {
        switch (type) {
            case MenuType::Main_Menu: {
                const sf::Vector2f buttonSize{200.f, 60.f};
                const float buttonX = static_cast<float>(windowSize.x) * 0.5f - buttonSize.x * 0.5f;
                return MenuBuilder()
                    .addButton("Play", {buttonX, 100.f}, buttonSize, []() {
                        std::cout << "Play\n";
                    })
                    .addButton("Settings", {buttonX, 200.f}, buttonSize, []() {
                        std::cout << "Settings\n";
                    })
                    .build();
            }
            default:
                std::cerr << "Tip de meniu necunoscut!\n";
                return Menu();
        }
    }
};
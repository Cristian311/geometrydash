#pragma once

#include "menu/Menu.h"
#include "menu/MenuBuilder.h"
#include <functional>
#include <iostream>
#include <string>
#include <vector>

class MenuFactory {
public:
    static Menu createMenu(MenuType type,
                           const sf::Vector2u& windowSize,
                           std::function<void(MenuAction)> onAction = nullptr) {
        switch (type) {
            case MenuType::Main_Menu: {
                const sf::Vector2f buttonSize{windowSize.x / 5.f, windowSize.y / 15.f};
                const float buttonX = static_cast<float>(windowSize.x) * 0.5f - buttonSize.x * 0.5f;
                return MenuBuilder()
                    .addButton("Play", {buttonX, 100.f}, buttonSize, [onAction]() {
                        if (onAction) onAction(MenuAction::Play);
                    })
                    .addButton("Settings", {buttonX, 200.f}, buttonSize, [onAction]() {
                        if (onAction) onAction(MenuAction::Settings);
                    })
                    .addButton("Quit", {buttonX, 300.f}, buttonSize, [onAction]() {
                        if (onAction) onAction(MenuAction::Quit);
                    })
                    .build();
            }
            default:
                std::cerr << "Tip de meniu necunoscut!\n";
                return Menu();
        }
    }

    static Menu createLevelsMenu(const sf::Vector2u& windowSize,
                                 const std::vector<std::string>& levelNames,
                                 std::function<void(std::size_t)> onLevelSelect,
                                 std::function<void(MenuAction)> onAction = nullptr) {
        const sf::Vector2f buttonSize{windowSize.x / 3.f, windowSize.y / 15.f};
        const float buttonX = static_cast<float>(windowSize.x) * 0.5f - buttonSize.x * 0.5f;
        const float spacing = buttonSize.y + 20.f;
        float currentY = 100.f;

        MenuBuilder builder;
        for (std::size_t i = 0; i < levelNames.size(); ++i) {
            builder.addButton(levelNames[i], {buttonX, currentY}, buttonSize, [onLevelSelect, i]() {
                if (onLevelSelect) onLevelSelect(i);
            });
            currentY += spacing;
        }

        builder.addButton("Back", {buttonX, currentY + 20.f}, buttonSize, [onAction]() {
            if (onAction) onAction(MenuAction::Back);
        });

        return builder.build();
    }
};
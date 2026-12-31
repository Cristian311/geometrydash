#pragma once

#include <ostream>
#include "render/RenderHandler.h"
#include "game/Player.h"
#include "game/Level.h"
#include "menu/MenuHandler.h"

enum class GameState {
    Main_Menu,
    Customize,
    Pause,
    Playing,
    Level_Editor,
    Levels_List,
    Settings
};

class GameManager {
private:
    sf::RenderWindow* window;
    RenderHandler renderer;

    std::vector<Level> levels;
    Level* currentLevel = nullptr;
    
    MenuHandler menuHandler;

    sf::Clock clock;
    float debugPrintTimer = 0.f;

    explicit GameManager(sf::RenderWindow& renderWindow);
    void handleEvents();
    void update();
    void render();
    void reset();
    void startLevel(std::size_t index);
    void handleMenuAction(MenuAction action);

public:
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    static GameManager& getInstance(sf::RenderWindow& renderWindow) {
        static GameManager instance(renderWindow);
        return instance;
    }

    void run();
    const sf::Vector2u getWindowSize() const { return window->getSize();}
    friend std::ostream& operator<<(std::ostream& os, const GameManager& game);
};

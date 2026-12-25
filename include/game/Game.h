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

class Game {
private:
    sf::RenderWindow* window;
    RenderHandler renderer;
    Player player;

    std::vector<Level> levels;
    Level* currentLevel = nullptr;
    int playing_level_id = -1;
    
    MenuHandler menuHandler;

    sf::Clock clock;
    float debugPrintTimer = 0.f;

    void handleEvents();
    void update();
    void render();
    void reset();

public:
    explicit Game(sf::RenderWindow& renderWindow);
    void run();
    friend std::ostream& operator<<(std::ostream& os, const Game& game);
};

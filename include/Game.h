#pragma once

#include <ostream>
#include <vector>
#include "SFML/Graphics.hpp"
#include "RenderHandler.h"
#include "Player.h"
#include "Obstacle.h"
#include "Level.h"

class Game {
private:
    sf::RenderWindow& window;
    RenderHandler renderer;
    Player player;
    int playing_level_id;
    std::vector<Obstacle> obstacles;
    std::vector<Level> levels;
    Level* currentLevel;
    sf::Clock clock;
    float debugPrintTimer = 0;
    void handleEvents();
    void update();
    void render();
    void reset();

public:
    explicit Game(sf::RenderWindow& renderWindow);
    void run();
    friend std::ostream& operator<<(std::ostream& os, const Game& game);
};

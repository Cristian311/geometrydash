#include <SFML/Graphics.hpp>
#include "game/GameManager.h"

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Geometry Dash");

    GameManager& game = GameManager::getInstance(window);
    game.run();

    return 0;
}

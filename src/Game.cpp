#include "Game.h"
#include <iostream>

constexpr float groundMargin = 25.f;
constexpr float playerHeight = 64.f;
constexpr float obstacleWidth = 60.f;
constexpr float obstacleHeight = 60.f;
constexpr float obstacleStartOffset = 120.f;

Game::Game(sf::RenderWindow& renderWindow)
    : window(renderWindow),
      renderer(renderWindow),
      player(sf::Color::Green) {
    const sf::Vector2u windowSize = window.getSize();
    const float groundY = static_cast<float>(windowSize.y) - groundMargin;

    player.setPosition({80.f, groundY - playerHeight});
    Level& level = levels.emplace_back("Stereo Madness", 0, 1, LevelDifficulty::Easy, &player);
    Obstacle initialObstacle(
        {
            static_cast<float>(windowSize.x) - obstacleStartOffset,
            groundY - obstacleHeight
        },
        obstacleWidth,
        obstacleHeight
    );
    level.addObstacle(initialObstacle);

    for (const auto& lvlobj : level.getLevelObjects()) {
        renderer.addObjectsToRender(lvlobj->getShape());
    }
    playing_level_id = level.play();
    
    window.setVerticalSyncEnabled(true);
    renderer.changeWindowName("Geometry Dash");
    renderer.setResolution(static_cast<int>(windowSize.x), static_cast<int>(windowSize.y));
    renderer.addObjectsToRender(player.getShape());
}

void Game::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
            keyPressed && keyPressed->code == sf::Keyboard::Key::Space) {
            player.jump();
        }
    }
}

void Game::update() {
    const sf::Vector2u windowSize = window.getSize();
    const float deltaSeconds = clock.restart().asSeconds();
    const float groundY = static_cast<float>(windowSize.y) - groundMargin;
    player.update(deltaSeconds, groundY);

    
    Level* currentLevel = levels[playing_level_id].isLevelPlaying()
                          ? &levels[playing_level_id]
                          : nullptr;

    if (currentLevel) {
        currentLevel->update(deltaSeconds, windowSize.x, groundY);
    }
    /*
    debugPrintTimer += deltaSeconds;
    if (debugPrintTimer >= 0.5f) {
        std::cout << *this << '\n';
        debugPrintTimer = 0.f;
    }
    */
}

void Game::reset() {
    player.reset();
    for (Obstacle& obstacle : obstacles) {
        obstacle.reset();
    }
    clock.restart();
}

void Game::render() {
    window.clear(sf::Color::Black);
    renderer.update();
    window.display();
}

void Game::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

std::ostream& operator<<(std::ostream& os, const Game& game) {
    os << "Game{\n"
       << game.player << "\n";
    for (const Obstacle& obstacle : game.obstacles) {
        os << obstacle << "\n";
    }
    os << game.renderer << "}";
    return os;
}

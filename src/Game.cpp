#include "Game.h"
#include <iostream>

constexpr float obstacleWidth = 60.f;
constexpr float obstacleHeight = 60.f;

Game::Game(sf::RenderWindow& renderWindow)
    : window(renderWindow),
      renderer(renderWindow),
      player(sf::Color::Green),
      menuHandler(renderWindow.getSize()) {
    const sf::Vector2u windowSize = window.getSize();
    //window settings
    window.setVerticalSyncEnabled(true);
    renderer.changeWindowName("Geometry Dash");
    renderer.setResolution(static_cast<int>(windowSize.x), static_cast<int>(windowSize.y));

    //level init
    Level& level = levels.emplace_back("Stereo Madness", 0, 1, LevelDifficulty::Easy, &player);
    Obstacle initialObstacle(
        {
            12.5f, 0.f
        },
        obstacleWidth,
        obstacleHeight
    );
    level.addObstacle(initialObstacle);

    for (const auto& levelObject : level.getLevelObjects()) {
        renderer.addObjectsToRender(levelObject->getShape());
    }
    player.setPosition({1.25f, 0.f});
    renderer.addObjectsToRender(player.getShape());
    
    Menu* activeMenu = menuHandler.getActiveMenu();
    if (activeMenu) {
        for (auto& button : activeMenu->getRenderObjects()) {
            renderer.addObjectsToRender(button);
        }
    }

    playing_level_id = level.play();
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
    const float deltaSeconds = clock.restart().asSeconds();
    player.update(deltaSeconds);

    this->currentLevel = levels[playing_level_id].isLevelPlaying()
                          ? &levels[playing_level_id]
                          : nullptr;

    if (currentLevel) {
        currentLevel->update(deltaSeconds);
    }

    debugPrintTimer += deltaSeconds;
    if (debugPrintTimer >= 0.5f) {
        std::cout << *this << '\n';
        debugPrintTimer = 0.f;
    }
}

void Game::reset() {
    if (currentLevel) {
        currentLevel->reset();
    } else {
        player.reset();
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
       << game.player << "\n"
       << game.renderer << "}";
    return os;
}

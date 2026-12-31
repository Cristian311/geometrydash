#include "game/GameManager.h"
#include <iostream>
#include <string>
#include <vector>

constexpr float obstacleWidth = 60.f;
constexpr float obstacleHeight = 60.f;

GameManager::GameManager(sf::RenderWindow& renderWindow)
    : window(&renderWindow),
      renderer(renderWindow),
      menuHandler(renderWindow) {
    //window settings
    const sf::Vector2u windowSize = window->getSize();
    window->setVerticalSyncEnabled(true);
    renderer.changeWindowName("Geometry Dash");
    renderer.setResolution(static_cast<int>(windowSize.x), static_cast<int>(windowSize.y));

    Player& player = Player::getInstance();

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
    player.setPosition({1.25f, 0.f});

    //build level list for menu
    std::vector<std::string> levelNames;
    for (const auto& lvl : levels) {
        levelNames.push_back(lvl.getName());
    }

    //menu setup
    menuHandler.setupLevelsMenu(
        levelNames,
        [this](std::size_t levelIndex) {
            startLevel(levelIndex);
        },
        [this](MenuAction action) {
            handleMenuAction(action);
        }
    );
    menuHandler.setupMainMenu([this](MenuAction action) {
        handleMenuAction(action);
    });
}

void GameManager::handleMenuAction(MenuAction action) {
    switch (action) {
        case MenuAction::Play:
            menuHandler.showLevelsMenu();
            break;
        case MenuAction::Back:
            menuHandler.showMainMenu();
            break;
        case MenuAction::Settings:
            std::cout << "Settings\n";
            break;
        case MenuAction::Quit:
            window->close();
            break;
    }
}

void GameManager::startLevel(std::size_t index) {
    if (index >= levels.size()) {
        return;
    }

    renderer.clearObjects();
    Level& level = levels[index];
    for (const auto& levelObject : level.getLevelObjects()) {
        renderer.addObjectsToRender(levelObject->getShape());
    }
    renderer.addObjectsToRender(Player::getInstance().getShape());

    level.play();
    currentLevel = &level;
    level.reset();
    clock.restart();

    menuHandler.clearActiveMenu();
}

void GameManager::handleEvents() {
    while (const std::optional event = window->pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window->close();
        }
        if (currentLevel) {
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
                keyPressed && keyPressed->code == sf::Keyboard::Key::Space) {
                Player::getInstance().jump();
            }
        }
        if (menuHandler.getActiveMenu()) {
            menuHandler.handleEvents(event);
        }
    }
}

void GameManager::update() {
    const float deltaSeconds = clock.restart().asSeconds();

    if (currentLevel && !currentLevel->isLevelPlaying()) {
        currentLevel = nullptr;
    }

    if (currentLevel) {
        Player::getInstance().update(deltaSeconds);
        currentLevel->update(deltaSeconds);
    }

    //print debug info every 0.5 seconds
    debugPrintTimer += deltaSeconds;
    if (debugPrintTimer >= 0.5f) {
        std::cout << *this << '\n';
        debugPrintTimer = 0.f;
    }
}

void GameManager::reset() {
    if (currentLevel) {
        currentLevel->reset();
    } else {
        Player::getInstance().reset();
    }
    clock.restart();
}

void GameManager::render() {
    window->clear(sf::Color::Black);
    renderer.update();
    menuHandler.draw(*window);
    window->display();
}

void GameManager::run() {
    while (window->isOpen()) {
        handleEvents();
        update();
        render();
    }
}

std::ostream& operator<<(std::ostream& os, const GameManager& game) {
    os << "GameManager{\n"
       << Player::getInstance() << "\n"
       << game.renderer << "}";
    return os;
}

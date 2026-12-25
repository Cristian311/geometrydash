#include "game/Level.h"
#include "SFML/Graphics.hpp"

int Level::count = 0;

Level::Level(const std::string &name, int id, int stars, LevelDifficulty difficulty, Player* player)
    : name(name), id(id), stars(stars), difficulty(difficulty), player(player), level_id(count++) {
    speed = Speed::Medium;
}

int Level::play() {
    playtime = 0;
    isPlaying = true;
    return this->id;
}
void Level::reset() {
    playtime = 0.f;
    currentPlayerPosition = 0.f;
    currentPlayerGridX = 0.f;
    pivot = 0;
    player->reset();
    for (const auto& levelobject : levelObjects) {
        levelobject->reset();
    }
}

void Level::addObstacle(const Obstacle& obstacle) {
    levelObjects.push_back(std::make_unique<Obstacle>(obstacle));
}

void Level::addBlock(const Block& block) {
    levelObjects.push_back(std::make_unique<Block>(block));
}

float Level::getSpeed(Speed speed) {
    switch (speed) {
        case Speed::Slow:
            return 5.f;
        case Speed::Medium:
            return 7.f;
        case Speed::Fast:
            return 9.f;
        case Speed::Very_Fast:
            return 11.f;
        default:
            return 7.f;
    }
}

void Level::update(const float deltaSeconds) {
    if (!isPlaying) {
        return;
    }

    const float speedBlocksPerSecond = getSpeed(this->speed);

    playtime += deltaSeconds;
    currentPlayerPosition = playtime * Grid::getInstance().getCellWidth() * speedBlocksPerSecond;
    currentPlayerGridX = currentPlayerPosition / Grid::getInstance().getCellWidth();

    for (const auto& lvlobj : levelObjects) {
        lvlobj->update(currentPlayerGridX);
        if (auto* obstacle = dynamic_cast<Obstacle*>(lvlobj.get())) {
            if (player->collidesWith(*obstacle)) {
                reset();
                break;
            }
        } else if ([[maybe_unused]] auto* block = dynamic_cast<Block*>(lvlobj.get())) {

        }
    }
}


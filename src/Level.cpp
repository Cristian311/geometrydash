#include "Level.h"
#include "SFML/Graphics.hpp"

int Level::count = 0;

Level::Level(const std::string &name, int id, int stars, LevelDifficulty difficulty, Player* player)
    : name(name), id(id), stars(stars), difficulty(difficulty), player(player), level_id(count++) {
    speed = Speed::Very_Fast;
}

int Level::play() {
    playtime = 0;
    isPlaying = true;
    return this->id;
}
void Level::reset() {
    player->reset();
    for(const auto& levelobject : levelObjects)
        levelobject->reset();
}
void Level::addObstacle(const Obstacle& obstacle) {
    levelObjects.push_back(std::make_unique<Obstacle>(obstacle));
}


float Level::getSpeed(Speed speed){
    switch(speed){
        case Speed::Slow:
            return 0.6f;
            break;
        case Speed::Medium:
            return 1.f;
            break;
        case Speed::Fast:
            return 1.7f;
            break;
        case Speed::Very_Fast:
            return 2.5f;
            break;
        default:
            return 1.f;
    }
}

int i = 0;
void Level::update(const float deltaSeconds, const float windowWidth, const float groundY) {
    if(!isPlaying)
        return;
    const float speed = getSpeed(this->speed);

    playtime += deltaSeconds;
    currentPlayerPosition = playtime * GridWidth * speed;
    currentPlayerGridX = currentPlayerPosition / GridWidth;
    const float speedPixelsPerSecond = GridWidth * speed;

    for(const auto& lvlobj : levelObjects){
        lvlobj->update(deltaSeconds, windowWidth, groundY, speedPixelsPerSecond);
        if (auto* obstacle = dynamic_cast<Obstacle*>(lvlobj.get())) {
            if(player->collidesWith(*obstacle)){
                reset();
            }
        } else if (auto* block = dynamic_cast<Block*>(lvlobj.get())) {

        }
        
        //std::cout << "Obstacle X: " << levelobject->getGridPosition().x << '\n';
    }
    //std::cout<< i++ <<'.' << "currentPlayerPosition: " << currentPlayerPosition << ' ' << "currentPlayerGridX: " << currentPlayerGridX << '\n';
}


#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "render/VertexArrayRenderObject.h"
#include "render/RectangleRenderObject.h"
#include "game/Obstacle.h"
#include "game/LevelObject.h"
#include "game/Player.h"
#include "game/Block.h"
#include "game/Grid.h"

constexpr float GridHeight = 64.f;
constexpr float GridWidth = 64.f;

enum class LevelDifficulty{
    Easy,
    Medium,
    Hard,
    Insane,
    Demon
};

enum class Speed{
    Slow,
    Medium,
    Fast,
    Very_Fast
};

class Level {
private: 
    std::string name;
    int id;
    int stars;
    LevelDifficulty difficulty;
    Speed speed;
    Player* player;

    std::vector<std::unique_ptr<LevelObject>> levelObjects;
    std::size_t pivot = 0;

    static int count;
    int level_id;

    bool isPlaying = false;
    float playtime = 0.f;
    float currentPlayerPosition = 0.f;
    float currentPlayerGridX = 0.f;
public:
    Level(const std::string& name, int id, int stars, LevelDifficulty difficulty, Player* player);

    void setName(const std::string& name) { this->name = name; }
    void setStars(int stars) { this->stars = stars; }
    void setLevelDifficulty(LevelDifficulty difficulty) { this->difficulty = difficulty; }

    const std::string& getName() const { return name; }
    int getStars() const { return stars; }
    LevelDifficulty getLevelDifficulty() const { return difficulty; }
    std::vector<std::unique_ptr<LevelObject>>& getLevelObjects() { return levelObjects; }

    static float getSpeed(Speed speed);

    bool isLevelPlaying() const { return isPlaying; }

    void addObstacle(const Obstacle& obstacle);
    void addBlock(const Block& block);
    void update(const float deltaSeconds);
    void reset();
    int play();
};
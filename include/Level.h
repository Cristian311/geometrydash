#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <VertexArrayRenderObject.h>
#include <RectangleRenderObject.h>
#include <Obstacle.h>
#include <LevelObject.h>
#include "Player.h"
#include "Block.h"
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
    std::vector<RenderObject*> renderObjects;
    std::vector<Obstacle> obstacles;
    std::vector<RectangleRenderObject> blocks;

    static int count;
    int level_id;

    bool isPlaying;
    float playtime;
    float currentPlayerPosition;
    float currentPlayerGridX;

    void updateRenderObjects(const float currentPlayerPosition);
public:
    Level(const std::string& name, int id, int stars, LevelDifficulty difficulty, Player* player);

    void setName(const std::string& name) { this->name = name; }
    void setStars(int stars) { this->stars = stars; }
    void setLevelDifficulty(LevelDifficulty difficulty) { this->difficulty = difficulty; }

    const std::string& getName() const { return name; }
    int getStars() const { return stars; }
    LevelDifficulty getLevelDifficulty() const { return difficulty; }
    const std::vector<RenderObject*>& getRenderObjects() const { return renderObjects; }
    std::vector<std::unique_ptr<LevelObject>>& getLevelObjects() { return levelObjects; }

    float getSpeed(Speed speed);
    
    bool isLevelPlaying() { return isPlaying; }
    
    void addObstacle(const Obstacle& obstacle);
    void update(const float deltaSeconds, const float windowWidth, const float groundY);
    void reset();
    int play();
};
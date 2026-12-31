#pragma once

#include <ostream>
#include <SFML/Graphics.hpp>
#include "render/RenderObject.h"
#include <string>
#include <vector>

class RenderHandler {
private:
    sf::RenderWindow* window;
    std::vector<RenderObject*> renderObjects;

public:
    explicit RenderHandler(sf::RenderWindow& renderWindow);
    void setResolution(int x, int y);
    void changeWindowName(const std::string& name);
    void addObjectsToRender(RenderObject& object);
    void clearObjects();
    void update();
    static void consoleWrite(const std::string& message);
    friend std::ostream& operator<<(std::ostream& os, const RenderHandler& obj);
};
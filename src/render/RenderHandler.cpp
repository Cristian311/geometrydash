#include "render/RenderHandler.h"
#include <iostream>

RenderHandler::RenderHandler(sf::RenderWindow& renderWindow)
    : window(&renderWindow) {}

void RenderHandler::addObjectsToRender(RenderObject& object) {
    renderObjects.push_back(&object);
}

void RenderHandler::clearObjects() {
    renderObjects.clear();
}

void RenderHandler::update() {
    for (auto* object : renderObjects) {
        object->update();
        window->draw(*object);
    }
}

void RenderHandler::setResolution(int x, int y) {
    sf::Vector2u size(static_cast<unsigned int>(x), static_cast<unsigned int>(y));
    window->setSize(size);

    consoleWrite("Set new Resolution X: " + std::to_string(size.x) + " Y: " + std::to_string(size.y));
}

void RenderHandler::changeWindowName(const std::string& name) {
    window->setTitle(name);
    consoleWrite("Set new window name: " + name);
}

void RenderHandler::consoleWrite(const std::string& message) {
    std::cout << message << std::endl;
}

std::ostream& operator<<(std::ostream& os, const RenderHandler& obj) {
    os << "RenderHandler deseneaza " << obj.renderObjects.size() << " obiecte \n";
    sf::Vector2u window_size = obj.window->getSize();
    os << "Marime fereastra X: " << window_size.x << " Y: " << window_size.y;
    os << "\nObiecte: \n";
    for (const auto* object : obj.renderObjects) {
        os << *object;
    }
    return os;
}
#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

class ResourceManager{
private:
    sf::Font font;
    ResourceManager();
public:
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    static ResourceManager& getInstance() {
        static ResourceManager instance;
        return instance;
    }

    void setFont(const std::string& file_path);
    const sf::Font& getFont() const;
};
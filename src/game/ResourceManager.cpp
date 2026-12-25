#include "game/ResourceManager.h"

ResourceManager::ResourceManager() {
    if (!font.openFromFile("textures/pusab/PUSAB___.otf")) {
        std::cerr << "Nu s-a putut incarca fontul!\n";
    }
}
void ResourceManager::setFont(const std::string& file_path){
    if (!font.openFromFile(file_path)) {
        std::cerr << "Nu s-a putut incarca fontul!\n";
    }
}
const sf::Font& ResourceManager::getFont() const {
    return font;
}
#pragma once

#include <ostream>
#include <SFML/Graphics.hpp>
#include <string>

class RenderObject : public sf::Drawable, public sf::Transformable {
protected:
    std::string name;
    int id = 0;
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override = 0;

public:
    virtual ~RenderObject() = default;

    const std::string& getName() const { return name; }
    void setName(const std::string& objectName) { name = objectName; }
    virtual void update() {}

    friend std::ostream& operator<<(std::ostream& os, const RenderObject& obj);
};

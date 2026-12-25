#include "render/RenderObject.h"

std::ostream& operator<<(std::ostream& os, const RenderObject& obj) {
    const auto position = obj.getPosition();
    const auto rotation = obj.getRotation();
    os << "RenderObject ["
       << "Nume: " << obj.name << ", "
       << "Pozitie: (X: " << position.x << ", Y: " << position.y << "), "
       << "Rotatie: (Degrees: " << rotation.asDegrees()
       << " Radians: " << rotation.asRadians() << ")"
       << "]\n";
    return os;
}
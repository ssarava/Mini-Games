#include <SFML/Graphics.hpp>
#include <iostream>

std::ostream& operator<<(std::ostream& os, sf::Vector2f vector) {
    os << "(" << vector.x << ", " << vector.y << ")";
    return os;
}

std::ostream& operator<<(std::ostream& os, sf::Vector2u vector) {
    os << "(" << vector.x << ", " << vector.y << ")";
    return os;
}

std::ostream& operator<<(std::ostream& os, sf::Vector2i vector) {
    os << "(" << vector.x << ", " << vector.y << ")";
    return os;
}
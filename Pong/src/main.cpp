#include <iostream>
#include "GameView.cpp"

std::ostream& operator<<(std::ostream& os, Direction direction) {
    if (direction == LEFT) {
        os << "Left";
    } else if (direction == RIGHT) {
        os << "Right";
    } else if (direction == UP) {
        os << "Up";
    } else {
        os << "Down";
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, sf::Vector2<Direction> direction) {
    os << "(" << direction.x << ", " << direction.y << ")";
    return os;
}

int main() {
    GameView window{GameView::DEFAULT_WIDTH, GameView::DEFAULT_HEIGHT, "Pong!"};
    Model& model = window.getModel();
    while (window.isOpen()) {
        window.handleEventsAndGameState();
        model.movePaddles();
        model.moveBall();
        window.drawObjects();
    }
    return 0;
}
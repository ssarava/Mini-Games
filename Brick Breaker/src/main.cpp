#include <iostream>
#include "GameView.cpp"


int main() {
    GameView view{700, 800, "moving rectangle!"};

    while (view.isOpen()) {
        if (view.gameOver()) {
            view.close();
            exit(EXIT_SUCCESS);
        }

        view.handleEvents();
        view.updateModel();

        view.clear(sf::Color{191, 214, 197});
        view.drawObjects();
        view.display();
    }
    return 0;
}
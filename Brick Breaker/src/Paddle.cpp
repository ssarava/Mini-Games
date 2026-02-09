// #include "Paddle.hpp"

// Paddle::Paddle(sf::Vector2f sizeIn, int screenWidthIn, int screenHeightIn): sf::RectangleShape(sizeIn), screenWidth{screenWidthIn}, screenHeight{screenHeightIn}, goingLeft{false}, goingRight{false} {
//     setFillColor(sf::Color::Black);
//     move({(screenWidth - getLocalBounds().size.x) / 2.0f, 7 * screenHeight / 8.0f});
// }

// const bool& Paddle::movingLeft() const {
//     return goingLeft;
// }

// const bool& Paddle::movingRight() const {
//     return goingRight;
// }

// void Paddle::moveLeft(bool shouldMoveLeft) {
//     goingLeft = shouldMoveLeft;
// }

// void Paddle::moveRight(bool shouldMoveRight) {
//     goingRight = shouldMoveRight;
// }


#include <SFML/Graphics.hpp>

struct Paddle: public sf::RectangleShape {

    private:
        int screenWidth, screenHeight;
        bool goingLeft{false}, goingRight{false};

    public:

        Paddle(sf::Vector2f sizeIn, int screenWidthIn, int screenHeightIn): sf::RectangleShape(sizeIn), screenWidth{screenWidthIn}, screenHeight{screenHeightIn} {
            setFillColor(sf::Color::Black);
            move({(screenWidth - getLocalBounds().size.x) / 2.0f, 7 * screenHeight / 8.0f});
        }

        const bool& movingLeft() const {
            return goingLeft;
        }

        const bool& movingRight() const {
            return goingRight;
        }

        void moveLeft(bool shouldMoveLeft) {
            goingLeft = shouldMoveLeft;
        }

        void moveRight(bool shouldMoveRight) {
            goingRight = shouldMoveRight;
        }
};
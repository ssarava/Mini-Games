#ifndef PADDLE_HPP
#define PADDLE_HPP

#include <SFML/Graphics.hpp>

struct Paddle: public sf::RectangleShape {

    private:
        int screenWidth, screenHeight;
        bool goingLeft, goingRight;

    public:

        Paddle(sf::Vector2f sizeIn, int screenWidthIn, int screenHeightIn);

        const bool& movingLeft() const;

        const bool& movingRight() const;

        void moveLeft(bool shouldMoveLeft);

        void moveRight(bool shouldMoveRight);
};

#endif
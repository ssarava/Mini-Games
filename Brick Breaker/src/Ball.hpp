#ifndef BALL_HPP
#define BALL_HPP

#include <SFML/Graphics.hpp>

enum Direction {
    LEFT, RIGHT, UP, DOWN
};

struct Ball: public sf::CircleShape {

    private:
        sf::Vector2<Direction> direction;
        int screenWidth, screenHeight;

    public:

        Ball(float radius, int screenWidthIn, int screenHeightIn);

        Ball(int screenWidthIn, int screenHeightIn);

        void setDirectionX(Direction dir);

        void setDirectionY(Direction dir);

        const sf::Vector2<Direction>& getDirection() const;
};

#endif
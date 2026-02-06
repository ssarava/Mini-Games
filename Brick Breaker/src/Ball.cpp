#include <SFML/Graphics.hpp>

enum Direction {
    LEFT, RIGHT, UP, DOWN
};

struct Ball: public sf::CircleShape {

    private:
        sf::Vector2<Direction> direction{sf::Vector2(RIGHT, DOWN)};
        int screenWidth, screenHeight;

    public:

        Ball(float radius, int screenWidthIn, int screenHeightIn): sf::CircleShape(radius), screenWidth{screenWidthIn}, screenHeight{screenHeightIn} {
            setPosition({screenWidth / 2.0f - radius, 2 * screenHeight / 7.0f});
            setFillColor(sf::Color(62, 79, 67));
        }

        Ball(int screenWidthIn, int screenHeightIn): Ball(5.0f, screenWidthIn, screenHeightIn) {
        }

        void setDirectionX(Direction direction) {
            this->direction.x = direction;
        }

        void setDirectionY(Direction direction) {
            this->direction.y = direction;
        }

        const sf::Vector2<Direction>& getDirection() const {
            return direction;
        }
};
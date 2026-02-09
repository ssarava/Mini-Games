#include <SFML/Graphics.hpp>

enum Direction {
    LEFT, RIGHT, UP, DOWN
};

struct Ball : public sf::CircleShape {

    private:
        sf::Vector2<Direction> direction{sf::Vector2(RIGHT, DOWN)};
        float speed{0.0f};

    public:
        static constexpr float DEFAULT_SIZE{5.0f};

        Ball(float radiusIn) : sf::CircleShape(radiusIn) {
            setOrigin({radiusIn, radiusIn});
            setFillColor(sf::Color::Red);
            srand(time(0));
            int randomNumber = rand();
            direction.x = ((randomNumber & 1) == 0) ? LEFT : RIGHT;
            std::cout << "size of Ball: " << sizeof(Ball) << std::endl;
        }

        Ball() : Ball(DEFAULT_SIZE) {}

        void setDirectionX(Direction direction) {
            this->direction.x = direction;
        }

        void setDirectionY(Direction direction) {
            this->direction.y = direction;
        }

        const sf::Vector2<Direction>& getDirection() const {
            return direction;
        }

        float getSpeed() {
            return speed;
        }

        void setSpeed(float newSpeed) {
            speed = newSpeed;
        }
};
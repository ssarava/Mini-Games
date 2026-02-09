#include <SFML/Graphics.hpp>

struct Paddle : public sf::RectangleShape {
    private:
        bool movingUp{false}, movingDown{false};
        float speed{0.0f};

    public:
        static constexpr float DEFAULT_HEIGHT = 40.0f;
        static constexpr float DEFAULT_WIDTH = 5.0f;
        static constexpr float DEFAULT_SPEED = 5.0f;

        Paddle() {
            setFillColor(sf::Color::White);
        }

        Paddle(sf::Vector2f positionIn) : sf::RectangleShape({DEFAULT_WIDTH, DEFAULT_HEIGHT}) {
            const auto& size = getLocalBounds().size;
            setOrigin({size.x / 2.0f, size.y / 2.0f});
            setPosition(positionIn);
        }

        Paddle(sf::Vector2f sizeIn, const auto& positionIn) : sf::RectangleShape(sizeIn) {
            const auto& size = getLocalBounds().size;
            setOrigin({size.x / 2.0f, size.y / 2.0f});
            setPosition(positionIn);
        }

        const bool isMovingUp() const {
            return movingUp;
        }

        const bool isMovingDown() const {
            return movingDown;
        }

        void setMovingUp(bool up) {
            movingUp = up;
        }

        void setMovingDown(bool down) {
            movingDown = down;
        }

        void setSpeed(float newSpeed) {
            speed = newSpeed;
        }

        const float& getSpeed() const {
            return speed;
        }
};
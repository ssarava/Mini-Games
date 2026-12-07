#include <SFML/Graphics.hpp>
// #include "Debug.cpp"

struct Bird: sf::IntRect {
    private:
        sf::Texture texture{};

    public:
        sf::Sprite sprite{texture};

        Bird(sf::Vector2f positionIn): sf::IntRect{} {
            sf::Image image;
            image.loadFromFile("/Users/Shashank_1/Desktop/Projects/Mini-Games/Flappy Bird/src/bird.png");
            texture.loadFromImage(image);
            sprite = sf::Sprite{texture};
            sprite.scale({4.0f, 4.0f});
            // std::cout << sizeof(Bird) << std::endl;
            sprite.setPosition(positionIn);
        }
};
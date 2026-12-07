#include <SFML/Graphics.hpp>
// #include "Debug.cpp"

struct Tube: sf::IntRect {
    private:
        sf::Texture texture{};

    public:
        sf::Sprite sprite{texture};

        Tube(sf::Vector2f positionIn): sf::IntRect{} {
            sf::Image image;
            // image.loadFromFile("/Users/Shashank_1/Desktop/Projects/Mini-Games/Flappy Bird/src/tube.png");
            // image.createMaskFromColor(sf::Color{0x71C5D4});
            // texture.loadFromImage(image);
            // sprite = sf::Sprite{texture};
            // sprite.scale({0.8f, 1.8f});
            // sprite.setPosition(positionIn);

            image.loadFromFile("/Users/Shashank_1/Desktop/Projects/Mini-Games/Flappy Bird/src/tube3.png");
            texture.loadFromImage(image);
            sprite = sf::Sprite{texture};
            sprite.scale({1.0f, 2.0f});
            sprite.rotate(sf::degrees(180.0f));
            sprite.setPosition(positionIn);
        }
};
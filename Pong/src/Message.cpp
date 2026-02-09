#include <SFML/Graphics.hpp>
#include <iostream>

struct Message : public sf::RectangleShape {
    private:
        float screenWidth{0.0f}, screenHeight{0.0f};
        sf::Text text{font, "Welcome to Pong", 60U};

    public:
        static const sf::Font font;
        Message() {
            std::cout << "size of Message: " << sizeof(Message) << std::endl;
        }
        Message(sf::Vector2f sizeIn) : screenWidth{sizeIn.x}, screenHeight{sizeIn.y}, sf::RectangleShape{{3.0f * sizeIn.x / 4.0f, 3.0f * sizeIn.y / 4.0f}} {
            
            // configure the bounding rectangle
            const auto& size = getSize();
            setOrigin({size.x / 2.0f, size.y / 2.0f});
            setPosition({screenWidth / 2.0f, screenHeight / 2.0f});
            setFillColor(sf::Color{151, 170, 196});
            
            // configure the text
            const auto& textSize = text.getLocalBounds().size;
            text.setOrigin({textSize.x / 2.0f, textSize.y / 2.0f});
            text.setFillColor(sf::Color::Red);
            text.setOutlineColor(sf::Color::Black);
            text.setOutlineThickness(3.0f);
            text.setPosition({size.x / 1.5f, size.y / 3.0f});
            std::cout << "size of Message: " << sizeof(Message) << std::endl;
        }

        sf::Text& getText() {
            return text;
        }
};

const sf::Font Message::font = sf::Font("/Users/Shashank_1/Desktop/Github/Mini-Games/Pong/src/font.ttf");
#include <SFML/Audio.hpp>
#include "Bird.cpp"
#include "Tube.cpp"
#include <iostream>

 
int main() {

    float scroll = 0.0f, offset = 1.0f;
    bool scrollingLeft = false, scrollingRight = true;
    // Create the main window
    int windowWidth{750}, windowHeight{500};
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(windowWidth, windowHeight)), "SFML window");
    window.setFramerateLimit(60);
    window.setPosition({0, 0});
 
    // Load a sprite to display
    sf::Texture bgTexture("/Users/Shashank_1/Desktop/Projects/Mini-Games/Flappy Bird/src/image.png"); 
    bgTexture.setRepeated(true);
    sf::Sprite sprite(bgTexture);
    sprite.setTextureRect(sf::IntRect({0, 0}, {windowWidth, windowHeight}));

    // scale background to window size
    const auto& spriteSize = sprite.getGlobalBounds().size;
    const auto& wSize = window.getSize();
    sprite.scale(sf::Vector2f(wSize.x / spriteSize.x, wSize.y / spriteSize.y));
 
    // Load a sound effect
    sf::SoundBuffer sb;
    bool backgroundLoaded = sb.loadFromFile("/Users/Shashank_1/Desktop/Projects/Mini-Games/Flappy Bird/src/slash.ogg");
    if (!backgroundLoaded) {
        std::cout << "Failed to load background" << std::endl;
        exit(1);
    }
    sf::Sound sound(sb);
    sf::Clock clock;

    // create bird
    Bird bird{{windowWidth / 4.0f, 2.0f * windowHeight / 9.0f}};

    // create tube
    Tube tube{{3.0f * windowWidth / 4.0f, 2.0f * windowHeight / 9.0f}};
    
 
    // Start the game loop
    while (window.isOpen()) {

        float currentTime = clock.restart().asSeconds();
        float fps = 1.0f / currentTime;
        std::string title{"FPS: " + std::to_string(fps)};
        window.setTitle(sf::String(title.c_str()));

        // Process events
        while (const std::optional event = window.pollEvent()) {
            
            if (event->is<sf::Event::Closed>()) {
				window.close();
			}
			
			if (event->is<sf::Event::KeyPressed>()) {
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Escape)) {
					std::cout << "ESC pressed" << std::endl;
					window.close();
				}

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) {
					std::cout << "Slash!" << std::endl;
                    sound.play();
				}

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left)) {
					// sprite.move({-10.0f, 0.0f});
                    // scrollingLeft = true;
				}

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right)) {
					// sprite.move({10.0f, 0.0f});
                    // scrollingRight= true;
				}
			}

            if (const auto keyReleased = event->getIf<sf::Event::KeyReleased>()) {
                if (keyReleased->scancode == sf::Keyboard::Scancode::Left) {
                    // scrollingLeft = false;
                }

                if (keyReleased->scancode == sf::Keyboard::Scancode::Right) {
                    // scrollingRight = false;
                }
            }
        }

        if (!(scrollingLeft && scrollingRight)) {
            if (scrollingLeft) {
                scroll -= offset;
            }
            if (scrollingRight) {
                scroll += offset;
            }
        }

        sprite.setTextureRect(sf::IntRect({static_cast<int>(scroll), 0}, {750, 500}));
 
        // Clear screen
        window.clear();
 
        // Draw the sprite
        window.draw(sprite);
        window.draw(bird.sprite);
        window.draw(tube.sprite);
 
        // Update the window
        window.display();
    }

    return 0;
}

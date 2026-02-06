#include <SFML/Graphics.hpp>
#include <iostream>
#include "Model.cpp"

struct GameView : public sf::RenderWindow {
    private:
        int width, height;
        sf::Clock clock;
        BrickBreaker model;

    public:
        const static int FPS = 60;

        GameView(int widthIn, int heightIn, std::string titleIn) : sf::RenderWindow(sf::VideoMode(sf::Vector2u(widthIn, heightIn)), titleIn), model{widthIn, heightIn} {
            setPosition({0, 0});
            setFramerateLimit(FPS);
        }

        void showFPS() {
            float currentTime = clock.restart().asSeconds();
            float fps = 1.0f / currentTime;
            std::string title{"FPS: " + std::to_string(fps)};
            setTitle(sf::String(title.c_str()));
        }

        void updateBrickBreaker() {
            model.handleBrickCollision();
            model.updatePaddle();
            model.updateBall();
        }

        const bool gameOver() {
            return model.isGameOver();
        }

        void drawBricks() {
            auto bricks = model.getBricks();
            for (int index = 0; index < bricks.size(); index++) {
                if (bricks.at(index).has_value()) {
                    draw(bricks.at(index).value());
                }
            }
        }

        void drawPaddle() {
            draw(model.getPaddle());
        }

        void drawBall() {
            draw(model.getBall());
        }

        void handleEvents() {

            while (auto event = pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    close();
                    exit(EXIT_SUCCESS);
                }
                if (const auto keyPressed = event->is<sf::Event::KeyPressed>()) {
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
                        close();
                        exit(EXIT_SUCCESS);
                    }

                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                        model.movePaddleLeft(true);
                    }

                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                        model.movePaddleRight(true);
                    }
                }

                if (const auto keyReleased = event->getIf<sf::Event::KeyReleased>()) {
                    if (keyReleased->scancode == sf::Keyboard::Scancode::Left) {
                        model.movePaddleLeft(false);
                    }
                    if (keyReleased->scancode == sf::Keyboard::Scancode::Right) {
                        model.movePaddleRight(false);
                    }
                }

                if (const auto mouseClicked = event->is<sf::Event::MouseButtonPressed>()) {
                    if (!model.gameStarted()) {
                        model.resume();
                    }
                    else {
                        model.pause();
                    }
                }
            }
        }
};

int main()
{
    GameView view{700, 800, "moving rectangle!"};

    while (view.isOpen())
    {
        if (view.gameOver()) {
            view.close();
            exit(EXIT_SUCCESS);
        }

        view.showFPS();
        view.handleEvents();
        view.updateBrickBreaker();

        view.clear(sf::Color{191, 214, 197});
        view.drawBricks();
        view.drawPaddle();
        view.drawBall();
        view.display();
    }
    return 0;
}
#include "Model.cpp"

struct GameView : public sf::RenderWindow {

    private:
        int width, height;
        std::vector<sf::RectangleShape> lines;
        Model model;
        sf::Text leftScoreText{Message::font, "0", 60U}, rightScoreText{Message::font, "0", 60U};
        Message message;
        
    
    public:
        bool removeWelcomeMessage = false;
        bool showGameOverMessage = false;
        static constexpr int DEFAULT_WIDTH{800}, DEFAULT_HEIGHT{600};
        GameView(int widthIn, int heightIn, std::string titleIn) : width{widthIn}, height{heightIn}, sf::RenderWindow(sf::VideoMode(sf::Vector2u(widthIn, heightIn)), titleIn), model{widthIn, heightIn} {
            message = Message(sf::Vector2f(static_cast<float>(width), static_cast<float>(height)));
            
            setFramerateLimit(60);
            const auto& lsTextSize = leftScoreText.getLocalBounds().size;
            leftScoreText.setOrigin({lsTextSize.x / 2.0f, lsTextSize.y / 2.0f});
            leftScoreText.setPosition({widthIn / 4.0f, heightIn / 8.0f});

            const auto& rsTextSize = rightScoreText.getLocalBounds().size;
            rightScoreText.setOrigin({rsTextSize.x / 2.0f, rsTextSize.y / 2.0f});
            rightScoreText.setPosition({3 * widthIn / 4.0f, heightIn / 8.0f});

            for (int startHeight = 5; startHeight < heightIn; startHeight += heightIn / 30) {
                sf::RectangleShape line({2.5f, 10.0f});
                sf::Vector2f size = line.getLocalBounds().size;
                line.setOrigin({size.x / 2.0f, size.y / 2.0f});
                line.setPosition({widthIn / 2.0f, (float) startHeight});
                line.setFillColor(sf::Color::White);
                lines.push_back(line);
            }
            std::cout << "size of GameView: " << sizeof(GameView) << std::endl;
        }
        
        void handleEventsAndGameState() {
            if (model.isGameOver()) {
                model.setGameOver();
                // model.startRound();
                if (!showGameOverMessage) {
                    showGameOverMessage = true;
                    messageGameOver();
                }
            }

            while (const auto& event = pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    close();
                    exit(EXIT_SUCCESS);
                }
                if (const bool keyPressed = event->is<sf::Event::KeyPressed>()) {
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
                        close();
                        exit(EXIT_SUCCESS);
                    }

                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
                        model.getLeftPaddle().setMovingUp(true);
                    }

                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
                        model.getLeftPaddle().setMovingDown(true);
                    }

                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                        model.getRightPaddle().setMovingUp(true);
                    }

                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                        model.getRightPaddle().setMovingDown(true);
                    }
                }

                if (const sf::Event::KeyReleased* keyReleased = event->getIf<sf::Event::KeyReleased>()) {
                    if (keyReleased->scancode == sf::Keyboard::Scancode::W) {
                        model.getLeftPaddle().setMovingUp(false);
                    }

                    if (keyReleased->scancode == sf::Keyboard::Scancode::S) {
                        model.getLeftPaddle().setMovingDown(false);
                    }
                    
                    if (keyReleased->scancode == sf::Keyboard::Scancode::Up) {
                        model.getRightPaddle().setMovingUp(false);
                    }

                    if (keyReleased->scancode == sf::Keyboard::Scancode::Down) {
                        model.getRightPaddle().setMovingDown(false);
                    }
                }

                if (const bool mouseClicked = event->is<sf::Event::MouseButtonPressed>()) {
                    if (model.getLeftScore() == 0 && model.getRightScore() == 0) {
                        // change message, THEN start game
                        if (!removeWelcomeMessage) {
                            removeWelcomeMessage = true;
                            messageCountDown();
                        }   
                        model.startGame();
                    }
                }
            }
        }

        void messageCountDown() {
            int counter = 3;

            // configure the text
            auto& text = message.getText();
            const auto& textPos = text.getPosition();
            text.setCharacterSize(300U);
            const auto& textSize = text.getLocalBounds().size;
            text.setFillColor(sf::Color::Red);
            text.setOutlineColor(sf::Color::Black);
            text.setOutlineThickness(3.0f);
            text.setPosition({textPos.x * 1.45f, textPos.y * 1.4f});
            text.setString(sf::String(std::to_string(counter)));

            sf::Clock clock;
            auto start = clock.restart().asMilliseconds();

            while (counter > 0) {
                auto elapsed = clock.getElapsedTime().asMilliseconds();
                handleEventsAndGameState();

                if (elapsed - start > 1000) {
                    clear();
                    counter --;
                    if (counter != 0) {
                        text.setString(sf::String{std::to_string(counter)});
                    }
                    start = 0;
                    clock.restart();
                }

                draw(message);
                draw(message.getText());
                display();
            }
        }

        void messageGameOver() {
            std::cout << "game over!" << std::endl;
            // configure the text
            auto& text = message.getText();
            const auto& textSize = text.getLocalBounds().size;
            const auto& textPos = text.getPosition();
            text.setOrigin({textSize.x / 2.0f, textSize.y / 2.0f});
            text.setFillColor(sf::Color::Red);
            text.setOutlineColor(sf::Color::Black);
            text.setOutlineThickness(3.0f);
            text.setCharacterSize(70);
            auto p1Score = model.getLeftScore(), p2Score = model.getRightScore();
            std::string winner = (p1Score > p2Score ? "P1" : "P2");
            text.setString(sf::String{"Game over!\n" + winner + " won!\n" + std::to_string(p1Score) + " - " + std::to_string(p2Score)});
            text.setPosition({textPos.x * 0.5f, textPos.y * 1.5f});

            draw(message);
            draw(message.getText());
            display();
        }

        void updateScoreText() {
            leftScoreText.setString(sf::String(std::to_string(model.getLeftScore())));
            rightScoreText.setString(sf::String(std::to_string(model.getRightScore())));
        }

        void drawObjects() {
            if (model.isGameInProgress()) {
                // clear window
                clear();

                
                updateScoreText();

                // render objects
                draw(leftScoreText);
                draw(rightScoreText);
            
                for (const auto& line: lines) {
                    draw(line);
                }
                
                draw(model.getBall());
                draw(model.getLeftPaddle());
                draw(model.getRightPaddle());
            } 
            else {
                // draw "welcome" or "game over screen"
                clear();
                draw(message);
                draw(message.getText());
            }
            

            // display
            display();
        }

        Model& getModel() {
            return model;
        }
};
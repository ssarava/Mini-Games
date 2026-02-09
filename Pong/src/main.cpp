#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <random>
#include <bit>

enum Direction {
    LEFT, RIGHT, UP, DOWN
};

std::ostream& operator<<(std::ostream& os, Direction direction) {
    if (direction == LEFT) {
        os << "Left";
    } else if (direction == RIGHT) {
        os << "Right";
    } else if (direction == UP) {
        os << "Up";
    } else {
        os << "Down";
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, sf::Vector2<Direction> direction) {
    os << "(" << direction.x << ", " << direction.y << ")";
    return os;
}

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

struct Model {
    private:
        int windowWidth, windowHeight;
        Ball ball{5.0f};
        Paddle leftPaddle;
        Paddle rightPaddle;
        unsigned int leftScore{0}, rightScore{0};
        static constexpr float ANGLE{45.0f};
        bool gameInProgress{false};

    public:
        Model(int widthIn, int heightIn): windowWidth{widthIn}, windowHeight{heightIn} {
            leftPaddle = Paddle{{windowWidth / 20.0f, windowHeight / 2.0f}};
            rightPaddle = {{19.0f * windowWidth / 20.0f, windowHeight / 2.0f}};

            ball.setPosition({windowWidth / 2.0f, windowHeight / 2.0f});
        }

        const int getLeftScore() const {
            return leftScore;
        }

        const int getRightScore() const {
            return rightScore;
        }

        const Ball& getBall() const {
            return ball;
        }

        bool isGameInProgress() {
            return gameInProgress;
        }

        bool isGameOver() {
            return leftScore >= 1 || rightScore >= 1;
        }

        void setGameOver() {
            gameInProgress = false;
        }

        Paddle& getLeftPaddle() {
            return leftPaddle;
        }

        Paddle& getRightPaddle() {
            return rightPaddle;
        }

        void moveBall() {
            int xDir = 0, yDir = 0;
            if (ball.getDirection().y == DOWN) {
                yDir = 1;
            }
            else if (ball.getDirection().y == UP) {
                yDir = -1;
            }

            if (ball.getDirection().x == RIGHT) {
                xDir = 1;
            }
            else if (ball.getDirection().x == LEFT) {
                xDir = -1;
            }
            float speed = ball.getSpeed();
            ball.move({xDir * speed 
                * cosf(ANGLE)
                , yDir * speed 
                * sinf(ANGLE)
            });

            handlePaddleBallCollision();
            handleBoundaryCollision();
        }

        void handlePaddleBallCollision() {
            float radius = ball.getRadius();
            const auto& bPos = ball.getPosition(); 

            const auto& lpSize = leftPaddle.getSize(), lpPos = leftPaddle.getPosition();
            float lpRight = lpPos.x + lpSize.x / 2.0f;
            float lpTop = lpPos.y - lpSize.y / 2.0f, lpBottom = lpPos.y + lpSize.y / 2.0f;

            const auto& rpSize = rightPaddle.getSize(), rpPos = rightPaddle.getPosition();
            float rpLeft = rpPos.x - rpSize.x / 2.0f;
            float rpTop = rpPos.y - rpSize.y / 2.0f, rpBottom = rpPos.y + rpSize.y / 2.0f;

            // ball bounces off right edge of left paddle
            if (bPos.x - radius <= lpRight && lpTop <= bPos.y && bPos.y <= lpBottom && lpPos.x < bPos.x) {
                std::cout << "left paddle hit" << std::endl;
                ball.setDirectionX(RIGHT);
            }
            // ball bounces off left edge of right paddle
            if (bPos.x + radius >= rpLeft && rpTop <= bPos.y && bPos.y <= rpBottom && bPos.x < rpPos.x) {
                std::cout << "right paddle hit" << std::endl;
                ball.setDirectionX(LEFT);
            }
        }

        void handleBoundaryCollision() {
            const auto& ballCenter = ball.getPosition();
            float rad = ball.getRadius();

            // handle left boundary collision (right player wins round)
            if (ballCenter.x + rad < 0.0f) {
                rightScore ++;
                resetRound();
            }

            // handle right boundary collision (right player wins round)
            if (ballCenter.x - rad > windowWidth) {
                leftScore ++;
                resetRound();
            }

            // handle top boundary collision
            if (ballCenter.y - rad < 0.0f) {
                ball.setDirectionY(DOWN);
            }

            // handle bottom boundary collision
            if (ballCenter.y + rad > windowHeight) {
                ball.setDirectionY(UP);
            }
        }

        void startGame() {
            gameInProgress = true;
            startRound();
        }

        void startRound() {
            ball.setSpeed(10.5f);
            leftPaddle.setSpeed(Paddle::DEFAULT_SPEED);
            rightPaddle.setSpeed(Paddle::DEFAULT_SPEED);
        }

        void movePaddles() {
            bool leftUp = leftPaddle.isMovingUp(), leftDown = leftPaddle.isMovingDown();
            bool rightUp = rightPaddle.isMovingUp(), rightDown = rightPaddle.isMovingDown();

            if (!(leftUp && leftDown)) {
                leftPaddle.move({0.0f, leftUp ? -leftPaddle.getSpeed() : 0.0f});
                leftPaddle.move({0.0f, leftDown ? leftPaddle.getSpeed() : 0.0f});
            }

            if (!(rightUp && rightDown)) {
                rightPaddle.move({0.0f, rightUp ? -rightPaddle.getSpeed() : 0.0f});
                rightPaddle.move({0.0f, rightDown ? rightPaddle.getSpeed() : 0.0f});
            }

            // handle boundary collisions
            const auto& leftCenter = leftPaddle.getPosition(), rightCenter = rightPaddle.getPosition();
            float leftRadius = leftPaddle.getSize().y / 2.0f, rightRadius = rightPaddle.getSize().y / 2.0f;

            // handle top boundary collision
            if (leftCenter.y <= leftRadius) {
                leftPaddle.setPosition({leftCenter.x, leftRadius});
            }

             if (rightCenter.y <= rightRadius) {
                rightPaddle.setPosition({rightCenter.x, rightRadius});
            }

            // handle bottom boundary
            if (leftCenter.y >= windowHeight - leftRadius) {
                leftPaddle.setPosition({leftCenter.x, windowHeight - leftRadius});
            }

            if (rightCenter.y >= windowHeight - rightRadius) {
                rightPaddle.setPosition({rightCenter.x, windowHeight - rightRadius});
            }
        }

        void resetRound() {
            ball.setPosition({windowWidth / 2.0f, windowHeight / 2.0f});
            ball.setSpeed(0.0f);
            srand(time(0));
            ball.setDirectionX(((rand() & 1) == 0) ? LEFT : RIGHT);
            srand(time(0));
            ball.setDirectionY(((rand() & 1) == 0) ? UP : DOWN);

            leftPaddle.setPosition({windowWidth / 20.0f, windowHeight / 2.0f});
            leftPaddle.setMovingUp(false);
            leftPaddle.setMovingDown(false);
            leftPaddle.setSpeed(0.0f);

            rightPaddle.setPosition({19.0f * windowWidth / 20.0f, windowHeight / 2.0f});
            rightPaddle.setMovingUp(false);
            rightPaddle.setMovingDown(false);
            rightPaddle.setSpeed(0.0f);
        }
};

static sf::Font font("/Users/Shashank_1/Desktop/Github/Mini-Games/Pong/src/font.ttf");

struct Message : public sf::RectangleShape {
    private:
        float screenWidth{0.0f}, screenHeight{0.0f};
        sf::Text text{font, "Welcome to Pong", 60U};

    public:
        Message() {}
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
            text.setPosition({size.x / 1.5f, size.y / 4.0f});
        }

        sf::Text& getText() {
            return text;
        }
};

struct GameView : public sf::RenderWindow {

    private:
        int width, height;
        std::vector<sf::RectangleShape> lines;
        Model model;
        sf::Text leftScoreText{font, "0", 60U};
        sf::Text rightScoreText{font, "0", 60U};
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

            while (const std::optional<sf::Event> event = pollEvent()) {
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
                    //  else {
                    //     if (!model.isGameOver()) {
                    //         model.setGameOver();
                    //         model.startRound();
                    //         showGameOverMessage = true;
                    //     }
                    // }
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

int main() {
    GameView window{GameView::DEFAULT_WIDTH, GameView::DEFAULT_HEIGHT, "Pong!"};
    Model& model = window.getModel();
    while (window.isOpen()) {
        window.handleEventsAndGameState();
        model.movePaddles();
        model.moveBall();
        window.drawObjects();
    }
    return 0;
}
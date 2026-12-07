#include <optional>
#include "Ball.cpp"
#include "Paddle.cpp"
#include <iostream>

struct Model {
    public:
        Model(int screenWidthIn, int screenHeightIn) : screenWidth(screenWidthIn), screenHeight(screenHeightIn), ball{5.0f, screenWidthIn, screenHeightIn}, paddle({200, 10}, screenWidthIn, screenHeightIn), gameStart{false}, gameOver{false}, numBricksHit{0}, angle{3.14159f / 5.0f}, speed{0.0f} {
            
            // initialize bricks
            float brickWidth = static_cast<float>(screenWidth / COLUMNS), brickHeight = static_cast<float>(screenHeight / 20.0f);
            for (int row = 0; row < ROWS; row++) {
                for (int col = 0; col < COLUMNS; col++) {

                    sf::RectangleShape newRect({brickWidth, brickHeight});
                    newRect.setFillColor(((row + col) & 1) == 0 ? sf::Color::Blue : sf::Color(255, 127, 0));
                    newRect.setPosition({static_cast<float>(col * brickWidth), static_cast<float>(row * brickHeight)});
                    bricks[row * COLUMNS + col] = std::make_optional(newRect);
                }
            }
        }

    private:
        int screenWidth, screenHeight;
        bool gameStart, gameOver;
        int numBricksHit;
        const float angle;
        const static int ROWS{4}, COLUMNS{5};
        float speed;
        std::array<std::optional<sf::RectangleShape>, ROWS * COLUMNS> bricks;
        Paddle paddle;
        Ball ball;

        void handlePaddleBounds() {
            auto pos = paddle.getPosition(), size = paddle.getSize();
            auto left = pos.x, right = pos.x + size.x;
            if (left <= 0) {
                paddle.setPosition({0.0f, pos.y});
            }
            if (right >= screenWidth) {
                paddle.setPosition({screenWidth - size.x, pos.y});
            }
        }

        /**
         * Calculates distance between a point (other) and an interval
         */
        float distance(float p1, float p2, float point) {
            if (point < p1) {
                return std::abs(p1 - point);
            }
            if (point > p2) {
                return std::abs(point - p2);
            }
            return 0.0f;
        }

        bool overlap(sf::RectangleShape &rect) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            auto rPos = rect.getPosition();
            auto rSize = rect.getSize();
            float rLeft = rPos.x, rRight = rPos.x + rSize.x;
            float rTop = rPos.y, rBottom = rPos.y + rSize.y;

            int xDist = distance(rLeft, rRight, bPos.x + radius), yDist = distance(rTop, rBottom, bPos.y + radius);
            return std::sqrtf(xDist * xDist + yDist * yDist) <= std::sqrtf(radius * radius);
        }

        // this works
        bool ballHitsTop(sf::RectangleShape &rect) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bBottom = bPos.y + radius;
            auto rPos = rect.getPosition();
            auto rSize = rect.getSize();
            float rLeft = rPos.x, rRight = rPos.x + rSize.x;
            float rTop = rPos.y;

            int xDist = distance(rLeft, rRight, bPos.x + radius);
            return xDist == 0.0f && bBottom + radius >= rTop;
        }

        // this works
        bool ballHitsBottom(sf::RectangleShape &rect) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bTop = bPos.y - radius;
            auto rSize = rect.getGlobalBounds().size;
            auto rPos = rect.getPosition();
            float rLeft = rPos.x, rRight = rPos.x + rSize.x;
            float rTop = rPos.y, rBottom = rPos.y + rSize.y;

            int xDist = distance(rLeft, rRight, bPos.x + radius);
            return xDist == 0.0f && bTop <= rBottom && bTop > rTop;
        }

        // todo ... needs work
        bool ballHitsLeft(sf::RectangleShape &rect) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bRight = bPos.x + radius;
            auto rPos = rect.getPosition();
            auto rSize = rect.getSize();
            float rLeft = rPos.x, rRight = rPos.x + rSize.x;
            float rTop = rPos.y, rBottom = rPos.y + rSize.y;

            int yDist = distance(rTop, rBottom, bPos.y + radius);
            return bRight < rRight && bRight >= rLeft && yDist == 0.0f;
        }

        // this works
        bool ballHitsRight(sf::RectangleShape &rect) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bLeft = bPos.x - radius;
            auto rPos = rect.getPosition();
            auto rSize = rect.getSize();
            float rLeft = rPos.x, rRight = rPos.x + rSize.x;
            float rTop = rPos.y, rBottom = rPos.y + rSize.y;

            int yDist = distance(rTop, rBottom, bPos.y + radius);
            return bLeft > rLeft && bLeft <= rRight && yDist == 0.0f;
        }

        void handlePaddleBallCollision() {
            auto pBounds = paddle.getGlobalBounds();
            auto rPos = paddle.getPosition();
            float rBottom = rPos.y + pBounds.size.y;

            auto bPos = ball.getPosition();
            float bTop = bPos.y;

            // pass if the ball completely passes the paddle
            if (bTop >= rBottom) {
                return;
            }

            if (overlap(paddle)) {

                if (ballHitsLeft(paddle)) {
                    ball.setDirectionX(LEFT);
                }

                if (ballHitsRight(paddle)) {
                    ball.setDirectionX(RIGHT);
                }
                ball.setDirectionY(UP);
            }
        }

    public:

        void movePaddleLeft(bool shouldMoveLeft) {
            paddle.moveLeft(shouldMoveLeft);
        }

        void movePaddleRight(bool shouldMoveRight) {
            paddle.moveRight(shouldMoveRight);
        }

        const Ball &getBall() const {
            return ball;
        }

        const Paddle &getPaddle() const {
            return paddle;
        }

        const auto &getBricks() const {
            return bricks;
        }

        void pause() {
            speed = 0.0f;
            gameStart = false;
        }

        void resume() {
            gameStart = true;
            speed = 8.5f;
        }

        const bool &gameStarted() const {
            return gameStart;
        }

        bool isGameOver() {
            return numBricksHit == ROWS * COLUMNS;
        }

        void handleBallBoundaryCollision() {
            auto pos = ball.getPosition();
            float rad = ball.getRadius();
            float bBottom = pos.y + 1.5 * rad, bTop = pos.y;
            float bLeft = pos.x, bRight = pos.x + 1.5 * rad;
            auto dirs = ball.getDirection();
            if (bLeft <= 0) {
                ball.setDirectionX(RIGHT);
            }
            if (bRight >= screenWidth) {
                ball.setDirectionX(LEFT);
            }
            if (bTop <= 0) {
                ball.setDirectionY(DOWN);
            }

            if (bBottom >= screenHeight) {
                ball.setDirectionY(UP);
            }
        }

        void updatePaddle() {
            if (paddle.movingLeft() && paddle.movingRight()) {
                return;
            }

            if (paddle.movingLeft()) {
                paddle.move({-5.0f, 0.0f});
            }

            if (paddle.movingRight()) {
                paddle.move({5.0f, 0.0f});
            }

            handlePaddleBounds();
        }

        void updateBall() {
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
            ball.move({xDir * speed * cosf(angle), yDir * speed * sinf(angle)});

            handlePaddleBallCollision();
            handleBallBoundaryCollision();
        }

        void handleBrickCollision() {
            for (int row = 0; row < ROWS; row++) {
                for (int col = 0; col < COLUMNS; col++) {
                    int index = row * COLUMNS + col;
                    if (bricks.at(index).has_value()) {
                        auto &brick = bricks.at(index).value();
                        if (overlap(brick)) {
                            std::cout << "ball overlaps with brick" << std::endl;
                            bricks.at(index) = std::nullopt;
                            numBricksHit++;

                            if (ballHitsBottom(brick)) {
                                std::cout << "ball hit bottom of brick" << std::endl << std::endl;
                                ball.setDirectionY(DOWN);
                                continue;
                            }
                            if (ballHitsTop(brick)) {
                                std::cout << "ball hit top of brick" << std::endl << std::endl;
                                ball.setDirectionY(UP);
                                continue;
                            }
                            if (ballHitsLeft(brick)) {
                                std::cout << "ball hit left of brick" << std::endl << std::endl;
                                ball.setDirectionX(LEFT);
                                continue;
                            }
                            if (ballHitsRight(brick)) {
                                std::cout << "ball hit right of brick" << std::endl << std::endl;
                                ball.setDirectionX(RIGHT);
                                continue;
                            }
                        }
                    }
                }
            }
        }
};
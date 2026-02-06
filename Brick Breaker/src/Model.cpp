#include <SFML/Graphics.hpp>
#include <optional>
#include "Ball.cpp"
#include "Paddle.cpp"

struct BrickBreaker {
    private:
        int screenWidth, screenHeight;
        bool gameStart{false}, gameOver{false};
        int numBricksHit{0};
        const float angle{3.14159f / 5.0f};
        const static int ROWS{4}, COLUMNS{5};
        float speed{0.0f};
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
            auto pPos = rect.getPosition();
            auto pSize = rect.getSize();
            float pLeft = pPos.x, pRight = pPos.x + pSize.x;
            float pTop = pPos.y, pBottom = pPos.y + pSize.y;

            int xDist = distance(pLeft, pRight, bPos.x + radius), yDist = distance(pTop, pBottom, bPos.y + radius);
            return std::sqrtf(xDist * xDist + yDist * yDist) <= std::sqrtf(radius * radius);
        }

        bool ballHitsTop(sf::RectangleShape &rect) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bBottom = bPos.y + radius;
            auto pPos = rect.getPosition();
            auto pSize = rect.getSize();
            float pLeft = pPos.x, pRight = pPos.x + pSize.x;
            float pTop = pPos.y;

            int xDist = distance(pLeft, pRight, bPos.x + radius);
            return xDist == 0.0f && bBottom + radius >= pTop;
        }

        bool ballHitsBottom(sf::RectangleShape &rect, sf::CircleShape &ball) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bTop = bPos.y - radius;
            auto pSize = rect.getGlobalBounds().size;
            auto pPos = rect.getPosition();
            float pLeft = pPos.x, pRight = pPos.x + pSize.x;
            float pTop = pPos.y, pBottom = pPos.y + pSize.y;

            int xDist = distance(pLeft, pRight, bPos.x + radius);
            return xDist == 0.0f && bTop <= pBottom && bTop > pTop;
        }

        bool ballHitsLeft(sf::RectangleShape &rect, sf::CircleShape &ball) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bRight = bPos.x + radius;
            auto pPos = rect.getPosition();
            auto pSize = rect.getSize();
            float pLeft = pPos.x, pRight = pPos.x + pSize.x;
            float pTop = pPos.y, pBottom = pPos.y + pSize.y;

            int yDist = distance(pTop, pBottom, bPos.y + radius);
            return bRight >= pLeft && bRight < pRight && yDist == 0.0f;
        }

        bool ballHitsRight(sf::RectangleShape &rect, sf::CircleShape &ball) {
            float radius = ball.getRadius();
            auto bPos = ball.getPosition();
            float bLeft = bPos.x - radius, bRight = bPos.x + radius;
            auto pPos = rect.getPosition();
            auto pSize = rect.getSize();
            float pLeft = pPos.x, pRight = pPos.x + pSize.x;
            float pTop = pPos.y, pBottom = pPos.y + pSize.y;

            int yDist = distance(pTop, pBottom, bPos.y + radius);
            return bLeft > pLeft && bLeft <= pRight && yDist == 0.0f;
        }

        void handlePaddleBallCollision() {
            auto pBounds = paddle.getGlobalBounds();
            auto pPos = paddle.getPosition();
            float pBottom = pPos.y + pBounds.size.y;

            auto bPos = ball.getPosition();
            float bTop = bPos.y;

            // pass if the ball completely passes the paddle
            if (bTop >= pBottom) {
                return;
            }

            if (overlap(paddle)) {

                if (ballHitsLeft(paddle, ball)) {
                    ball.setDirectionX(LEFT);
                }

                if (ballHitsRight(paddle, ball)) {
                    ball.setDirectionX(RIGHT);
                }
                ball.setDirectionY(UP);
            }
        }

    public:
        BrickBreaker(int screenWidthIn, int screenHeightIn) : screenWidth(screenWidthIn), screenHeight(screenHeightIn), ball{5.0f, screenWidthIn, screenHeightIn}, paddle({200, 10}, screenWidthIn, screenHeightIn) {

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
                    if (bricks.at(index).has_value())
                    {
                        auto &brick = bricks.at(index).value();
                        if (overlap(brick))
                        {

                            bricks.at(index) = std::nullopt;
                            numBricksHit++;

                            if (ballHitsBottom(brick, ball))
                            {
                                ball.setDirectionY(DOWN);
                                return;
                            }
                            if (ballHitsTop(brick))
                            {
                                ball.setDirectionY(UP);
                                return;
                            }
                            if (ballHitsLeft(brick, ball))
                            {
                                ball.setDirectionX(LEFT);
                                return;
                            }
                            if (ballHitsRight(brick, ball))
                            {
                                ball.setDirectionX(LEFT);
                                return;
                            }
                        }
                    }
                }
            }
        }
};
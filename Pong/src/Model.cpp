#include <iostream>
#include <random>
#include "Ball.cpp"
#include "Paddle.cpp"
#include "Message.cpp"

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
            std::cout << "size of Model: " << sizeof(Model) << std::endl;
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
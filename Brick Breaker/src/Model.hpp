#ifndef MODEL_HPP
#define MODEL_HPP

#include <optional>
#include "Ball.hpp"
#include "Paddle.hpp"

using brickArrayType = std::array<std::optional<sf::RectangleShape>, 20>;

struct Model {
    public:
        Model(int screenWidthIn, int screenHeightIn);

    private:
        int screenWidth, screenHeight;
        bool gameStart, gameOver;
        int numBricksHit;
        const float angle;
        const static int ROWS = 4, COLUMNS = 5;
        float speed;
        brickArrayType bricks;
        Paddle paddle;
        Ball ball;

        void handlePaddleBounds();

        /**
         * Calculates distance between a point (other) and an interval
         */
        float distance(float p1, float p2, float point);

        bool overlap(sf::RectangleShape &rect);

        bool ballHitsTop(sf::RectangleShape &rect);

        bool ballHitsBottom(sf::RectangleShape &rect, sf::CircleShape &ball);

        bool ballHitsLeft(sf::RectangleShape &rect, sf::CircleShape &ball);

        bool ballHitsRight(sf::RectangleShape &rect, sf::CircleShape &ball);

        void handlePaddleBallCollision();

    public:

        void movePaddleLeft(bool shouldMoveLeft);

        void movePaddleRight(bool shouldMoveRight);

        const Ball &getBall() const;

        const Paddle &getPaddle() const;

        const brickArrayType &getBricks() const;

        void pause();

        void resume();

        const bool &gameStarted() const;

        bool isGameOver();

        void handleBallBoundaryCollision();

        void updatePaddle();

        void updateBall();

        void handleBrickCollision();
};

#endif
#pragma once
#include "State.hpp"
#include "TacticPaddle.hpp"
#include "Ball.hpp"
#include "Brick.hpp"
#include "PowerUp.hpp"
#include <vector>

enum class Difficulty { Normal, Hard };

class BreakoutState : public State {
public:
    BreakoutState(Difficulty diff = Difficulty::Normal);
    virtual ~BreakoutState(); // Virtual destructor for memory safety

    void Update(float dt) override;
    void Draw() override;

private:
    void ResetGame();
    void InitLevel();
    void HandleCollisions();
    void SpawnPowerUp(Vector2 pos);

    // Game Members
    TacticPaddle paddle;
    Ball ball;
    std::vector<Brick> bricks;
    std::vector<PowerUp> powerUps;
	Sound paddleHitSound;

    int score;
    int lives;
    int currentStage;
    bool isGameOver;
    bool isLevelCleared;
    bool isPaused;
    bool isBallAttached;
    Difficulty currentDifficulty;

    // Audio Members (Declared only once)
    Sound brickHitSound;
    Sound soundPool[4];
    int poolIndex;

    // Power-ups
    bool isStrongBallActive;
    float strongBallTimer;
};
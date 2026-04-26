#pragma once
#include "State.hpp"
#include "raylib.h"

class ClassicPongState : public State {
public:
    ClassicPongState();
	virtual ~ClassicPongState(); // Destructor to unload resources

    void Update(float dt) override;
    void Draw() override;

private:
    // Audio
    Sound paddleHitSound;

    // Ball Physics
    Vector2 ballPos;
    Vector2 ballVel;
    float ballRadius;

    // Paddle Physics
    Rectangle leftPaddle;
    Rectangle rightPaddle;
    float paddleSpeed;

    // Score
    int leftScore;
    int rightScore;

    // Screen Constants
    const float screenW = 1280.0f;
    const float screenH = 720.0f;

    // Helper Function for Drawing
    void DrawGradientPaddle(Rectangle rect);
};
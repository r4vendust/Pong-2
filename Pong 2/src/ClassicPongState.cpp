#include <algorithm> 
#include "ClassicPongState.hpp"
#include "StateManager.hpp"
#include "MenuState.hpp"
#include "raylib.h"
#include "raymath.h"

ClassicPongState::ClassicPongState() {
    paddleHitSound = LoadSound("assets/SFX/racket/racket_tennis_1.mp3");

    ballRadius = 12.0f;
    ballPos = { screenW / 2.0f, screenH / 2.0f };
    ballVel = { 550.0f, 350.0f };

    leftPaddle = { 50, screenH / 2.0f - 60, 22, 120 };
    rightPaddle = { screenW - 72, screenH / 2.0f - 60, 22, 120 };

    paddleSpeed = 800.0f; // Player speed is much faster than the AI to ensure a fair challenge
    leftScore = 0;
    rightScore = 0;
}

ClassicPongState::~ClassicPongState() {
    UnloadSound(paddleHitSound);
}

void ClassicPongState::Update(float dt) {
    // --- 1. BALL MOVEMENT ---
    ballPos.x += ballVel.x * dt;
    ballPos.y += ballVel.y * dt;

    // --- 2. COLLISION CEILING/GROUND ---
    if (ballPos.y - ballRadius < 0) {
        ballPos.y = ballRadius;
        ballVel.y *= -1;
    }
    else if (ballPos.y + ballRadius > screenH) {
        ballPos.y = screenH - ballRadius;
        ballVel.y *= -1;
    }

    // --- 3. PLAYER CONTROLLER (W/S) ---
    if (IsKeyDown(KEY_W)) leftPaddle.y -= paddleSpeed * dt;
    if (IsKeyDown(KEY_S)) leftPaddle.y += paddleSpeed * dt;

    // --- 4. AI WITH LIMITED SPEED (the "human" brain) ---

    // The AI only moves when the ball is coming and has passed the middle of the field
    if (ballVel.x > 0 && ballPos.x > (screenW * 0.5f)) {
        float targetY = ballPos.y - (rightPaddle.height / 2.0f);

        // AI SPEED: Fixed at 450 (much lower than the player's 800)
        // This ensures it cannot reach fast balls in the corners
        float aiMaxSpeed = 460.0f;

        if (rightPaddle.y < targetY - 5) {
            rightPaddle.y += aiMaxSpeed * dt;
        }
        else if (rightPaddle.y > targetY + 5) {
            rightPaddle.y -= aiMaxSpeed * dt;
        }
    }

    // SCREEN LOCKS
    leftPaddle.y = std::clamp(leftPaddle.y, 0.0f, screenH - leftPaddle.height);
    rightPaddle.y = std::clamp(rightPaddle.y, 0.0f, screenH - rightPaddle.height);

    // --- 5. IMPACT LOGIC (GRADIENT) ---
    if (CheckCollisionCircleRec(ballPos, ballRadius, leftPaddle)) {
        ballVel.x *= -1.05f;
        ballPos.x = leftPaddle.x + leftPaddle.width + ballRadius;

        float relativeHit = (ballPos.y - leftPaddle.y) / leftPaddle.height;

        if (relativeHit < 0.33f) {      // Green
            ballVel.y = -650.0f; // Hits upwards at 650px/s (AI only moves at 460!)
        }
        else if (relativeHit > 0.66f) { // Red
            ballVel.y = 650.0f;  // Hits downwards at 650px/s
        }
        else {                          // White
            ballVel.y *= 0.5f;
        }

        PlaySound(paddleHitSound);
    }

    // AI collision
    if (CheckCollisionCircleRec(ballPos, ballRadius, rightPaddle)) {
        ballVel.x *= -1.05f;
        ballPos.x = rightPaddle.x - ballRadius;
        ballVel.y *= 1.05f;
        PlaySound(paddleHitSound);
    }

    // --- 6. SCORING ---
    if (ballPos.x < 0 || ballPos.x > screenW) {
        if (ballPos.x < 0) rightScore++; else leftScore++;
        ballPos = { screenW / 2.0f, screenH / 2.0f };
        ballVel.x = (ballVel.x > 0) ? -550.0f : 550.0f;
        ballVel.y = (float)GetRandomValue(-200, 200);
    }

    if (IsKeyPressed(KEY_M)) StateManager::Get().ChangeState(std::make_unique<MenuState>());
}

void ClassicPongState::DrawGradientPaddle(Rectangle rect) {
    float h3 = rect.height / 3.0f;
    DrawRectangle((int)rect.x, (int)rect.y, (int)rect.width, (int)h3, LIME);
    DrawRectangle((int)rect.x, (int)(rect.y + h3), (int)rect.width, (int)h3, RAYWHITE);
    DrawRectangle((int)rect.x, (int)(rect.y + h3 * 2), (int)rect.width, (int)h3, RED);
    DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);
}

void ClassicPongState::Draw() {
    ClearBackground(BLACK);
    for (int i = 10; i < screenH; i += 40) DrawRectangle((int)(screenW / 2 - 2), i, 4, 20, DARKGRAY);
    DrawText(TextFormat("%d", leftScore), (int)(screenW / 4), 60, 80, WHITE);
    DrawText(TextFormat("%d", rightScore), (int)(screenW * 3 / 4), 60, 80, WHITE);
    DrawCircleV(ballPos, ballRadius, WHITE);
    DrawGradientPaddle(leftPaddle);
    DrawGradientPaddle(rightPaddle);
}
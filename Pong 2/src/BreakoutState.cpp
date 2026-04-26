#include "BreakoutState.hpp"
#include "InputManager.hpp"
#include "StateManager.hpp"
#include "MenuState.hpp"
#include "raymath.h"
#include <algorithm>

const float VW = 1280.0f;
const float VH = 720.0f;

BreakoutState::BreakoutState(Difficulty diff)
    : paddle(560.0f, 650.0f, 180.0f, 25.0f, 850.0f, RAYWHITE, SKYBLUE, LIME, PaddleOrientation::Horizontal),
    ball({ 640.0f, 500.0f }, { 0.0f, 0.0f }, 10.0f, WHITE)
{
	paddleHitSound = LoadSound("assets/SFX/racket/racket_tennis_1.mp3");
    currentDifficulty = diff;
    currentStage = 1;

    // Inicialização do Áudio
    brickHitSound = LoadSound("assets/SFX/brick/brick_3.mp3");
    for (int i = 0; i < 4; i++) {
        soundPool[i] = LoadSoundAlias(brickHitSound);
    }
    poolIndex = 0;

    ResetGame();
}

BreakoutState::~BreakoutState() {
    for (int i = 0; i < 4; i++) {
        UnloadSoundAlias(soundPool[i]);
    }
    UnloadSound(brickHitSound);
	UnloadSound(paddleHitSound);
}

void BreakoutState::ResetGame() {
    lives = 3; score = 0;
    isGameOver = false; isLevelCleared = false; isPaused = false;
    isStrongBallActive = false; strongBallTimer = 0.0f;
    powerUps.clear();
    isBallAttached = true;
    InitLevel();
}

void BreakoutState::InitLevel() {
    bricks.clear();
    const float brickW = 140.0f;
    const float brickH = 40.0f;
    const float pad = 10.0f;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 8; j++) {
            Brick b;
            b.rect = { 45.0f + j * (brickW + pad), 80.0f + i * (brickH + pad), brickW, brickH };
            b.active = true;
            b.health = (currentStage == 1) ? 1 : GetRandomValue(1, 3);
            b.color = (i == 0) ? RED : (i == 1) ? ORANGE : (i == 2) ? YELLOW : (i == 3) ? GREEN : BLUE;
            bricks.push_back(b);
        }
    }
}

void BreakoutState::SpawnPowerUp(Vector2 pos) {
    if (GetRandomValue(1, 100) <= 20) {
        PowerUp p;
        p.position = pos; p.radius = 18.0f; p.active = true;
        Vector2 paddleCenter = { paddle.rect.x + paddle.rect.width / 2.0f, paddle.rect.y + paddle.rect.height / 2.0f };
        Vector2 dir = Vector2Normalize(Vector2Subtract(paddleCenter, pos));
        p.velocity = Vector2Scale(dir, 180.0f);
        p.type = (GetRandomValue(1, 10) <= 8) ? PowerUpType::StrongBall : PowerUpType::ExtraLife;
        powerUps.push_back(p);
    }
}

void BreakoutState::Update(float dt) {
    auto& input = InputManager::Get();

    if (!isGameOver && !isLevelCleared && input.IsPressed(InputAction::Pause)) isPaused = !isPaused;

    if (isPaused || isGameOver || isLevelCleared) {
        if (isGameOver && IsKeyPressed(KEY_R)) { currentStage = 1; ResetGame(); }
        else if (isLevelCleared && IsKeyPressed(KEY_R)) { currentStage++; isLevelCleared = false; isBallAttached = true; InitLevel(); powerUps.clear(); }
        if (IsKeyPressed(KEY_M)) StateManager::Get().ChangeState(std::make_unique<MenuState>());
        return;
    }

    if (input.IsDown(InputAction::MoveLeft)) paddle.rect.x -= paddle.speed * dt;
    if (input.IsDown(InputAction::MoveRight)) paddle.rect.x += paddle.speed * dt;
    paddle.rect.x = std::clamp(paddle.rect.x, 0.0f, VW - paddle.rect.width);

    if (isBallAttached) {
        ball.position.x = paddle.rect.x + paddle.rect.width / 2.0f;
        ball.position.y = paddle.rect.y - ball.radius - 2.0f;
        if (IsKeyPressed(KEY_SPACE)) { isBallAttached = false; ball.velocity = { 0.0f, -500.0f }; }
        return;
    }

    if (isStrongBallActive) {
        strongBallTimer -= dt;
        if (strongBallTimer <= 0) isStrongBallActive = false;
    }

    for (auto& p : powerUps) {
        if (p.active) {
            p.Update(dt);
            if (CheckCollisionCircleRec(p.position, p.radius, paddle.rect)) {
                p.active = false;
                if (p.type == PowerUpType::StrongBall) { isStrongBallActive = true; strongBallTimer = 10.0f; }
                else lives++;
            }
            if (p.position.y > VH + 50) p.active = false;
        }
    }

    ball.Update(dt);
    if (ball.position.x - ball.radius < 0) { ball.position.x = ball.radius; ball.BounceX(); }
    else if (ball.position.x + ball.radius > VW) { ball.position.x = VW - ball.radius; ball.BounceX(); }
    if (ball.position.y - ball.radius < 0) { ball.position.y = ball.radius; ball.BounceY(); }

    if (ball.position.y > VH) {
        lives--; isStrongBallActive = false; isBallAttached = true;
        if (lives <= 0) isGameOver = true;
    }

    HandleCollisions();
}

void BreakoutState::HandleCollisions() {
    for (auto& b : bricks) {
        if (b.active && CheckCollisionCircleRec(ball.position, ball.radius, b.rect)) {

            // Tocar som da pool
            PlaySound(soundPool[poolIndex]);
            poolIndex = (poolIndex + 1) % 4;

            if (isStrongBallActive) b.health = 0; else b.health--;
            if (b.health <= 0) {
                b.active = false; score += 100;
                SpawnPowerUp({ b.rect.x + b.rect.width / 2.0f, b.rect.y + b.rect.height / 2.0f });
            }
            else score += 20;

            ball.BounceY();
            if (currentDifficulty == Difficulty::Hard) {
                float brickCenterX = b.rect.x + b.rect.width / 2.0f;
                float relativeImpact = (ball.position.x - brickCenterX) / (b.rect.width / 2.0f);
                ball.velocity.x += relativeImpact * 300.0f;
            }
            else ball.velocity.x *= 0.6f;

            ball.velocity.x = std::clamp(ball.velocity.x, -800.0f, 800.0f);
            ball.velocity = Vector2Scale(ball.velocity, 1.01f);
            break;
        }
    }

    bool activeFound = false;
    for (const auto& b : bricks) { if (b.active) { activeFound = true; break; } }
    if (!activeFound) isLevelCleared = true;

    if (CheckCollisionCircleRec(ball.position, ball.radius, paddle.rect)) {
		PlaySound(paddleHitSound);

        ball.BounceY();
        ball.position.y = paddle.rect.y - ball.radius;
        float paddleCenterX = paddle.rect.x + paddle.rect.width / 2.0f;
        float relativeImpact = (ball.position.x - paddleCenterX) / (paddle.rect.width / 2.0f);
        ball.velocity.x = relativeImpact * 650.0f;
    }
}

void BreakoutState::Draw() {
    // 1. Desenha o Jogo (Fundo)
    for (const auto& b : bricks) b.Draw();
    for (const auto& p : powerUps) if (p.active) p.Draw();
    paddle.Draw(false, false);

    Color ballCol = isStrongBallActive ? GOLD : WHITE;
    DrawCircleV(ball.position, ball.radius, ballCol);

    // 2. HUD (Informações de tela)
    DrawText(TextFormat("SCORE: %05d", score), 40, 25, 25, RAYWHITE);
    DrawText(TextFormat("LIVES: %d", lives), (int)(VW - 150), 25, 25, (lives == 1 ? RED : GREEN));
    DrawText(TextFormat(currentDifficulty == Difficulty::Hard ? "HARD MODE" : "NORMAL MODE"), (int)(VW / 2 - 65), 25, 20, GOLD);
    DrawText(TextFormat("STAGE: %d", currentStage), (int)(VW / 2 - 40), 50, 15, GRAY);

    if (isBallAttached && !isGameOver && !isLevelCleared) {
        DrawText("PRESS SPACE TO LAUNCH", (int)(VW / 2 - 140), (int)(VH - 100), 20, RAYWHITE);
    }

    if (isStrongBallActive) {
        DrawText(TextFormat("STRONG BALL: %.1fs", strongBallTimer), 40, 60, 20, GOLD);
    }

    // 3. OVERLAYS (As telas de estado)

    // Tela de Pausa
    if (isPaused) {
        DrawRectangle(0, 0, (int)VW, (int)VH, Fade(BLACK, 0.6f));
        DrawText("PAUSED", (int)(VW / 2 - 80), (int)(VH / 2 - 40), 40, LIGHTGRAY);
        DrawText("Press [P] to Resume or [M] for Menu", (int)(VW / 2 - 180), (int)(VH / 2 + 20), 20, GRAY);
    }

    // Tela de Game Over
    if (isGameOver) {
        DrawRectangle(0, 0, (int)VW, (int)VH, Fade(BLACK, 0.8f));
        DrawText("GAME OVER", (int)(VW / 2 - 110), (int)(VH / 2 - 60), 40, RED);
        DrawText(TextFormat("FINAL SCORE: %d", score), (int)(VW / 2 - 85), (int)(VH / 2), 20, RAYWHITE);
        DrawText("Press [R] to Restart", (int)(VW / 2 - 100), (int)(VH / 2 + 60), 20, GRAY);
        DrawText("Press [M] for Menu", (int)(VW / 2 - 90), (int)(VH / 2 + 90), 20, GRAY);
    }

    // TELA DE VITÓRIA (O que estava faltando!)
    if (isLevelCleared) {
        DrawRectangle(0, 0, (int)VW, (int)VH, Fade(DARKBLUE, 0.8f));
        DrawText("LEVEL CLEARED!", (int)(VW / 2 - 150), (int)(VH / 2 - 60), 40, GOLD);
        DrawText(TextFormat("STAGE %d COMPLETE", currentStage), (int)(VW / 2 - 90), (int)(VH / 2), 20, RAYWHITE);

        DrawText("Press [R] for Next Level", (int)(VW / 2 - 120), (int)(VH / 2 + 60), 20, RAYWHITE);
        DrawText("Press [M] for Menu", (int)(VW / 2 - 90), (int)(VH / 2 + 90), 20, GRAY);
    }
}
#include "DifficultySelectState.hpp"
#include "StateManager.hpp"
#include "BreakoutState.hpp"
#include "raylib.h"

void DifficultySelectState::Update(float dt) {
    // Player chooses difficulty; BreakoutState is created only after selection
    if (IsKeyPressed(KEY_ONE)) {
        StateManager::Get().ChangeState(std::make_unique<BreakoutState>(Difficulty::Normal));
    }
    if (IsKeyPressed(KEY_TWO)) {
        StateManager::Get().ChangeState(std::make_unique<BreakoutState>(Difficulty::Hard));
    }

    // If you want to allow returning to the menu
    if (IsKeyPressed(KEY_ESCAPE)) {
        // StateManager::Get().ChangeState(std::make_unique<MenuState>());
    }
}

void DifficultySelectState::Draw() {
    const float VW = 1280;
    const float VH = 720;

    ClearBackground(BLACK);

    // Title
    DrawText("CHOOSE YOUR CHALLENGE", (int)VW / 2 - 250, 150, 40, GOLD);

    // Normal Mode rectangle
    DrawRectangleLines((int)VW / 2 - 300, 300, 600, 80, GREEN);
    DrawText("[1] NORMAL MODE", (int)VW / 2 - 120, 325, 25, RAYWHITE);
    DrawText("Standard physics. Ball stays centered.", (int)VW / 2 - 160, 390, 15, GRAY);

    // Hard Mode rectangle
    DrawRectangleLines((int)VW / 2 - 300, 450, 600, 80, RED);
    DrawText("[2] HARD MODE", (int)VW / 2 - 100, 475, 25, RAYWHITE);
    DrawText("Chaotic physics. Bricks deflect the ball based on impact zone.", (int)VW / 2 - 240, 540, 15, GRAY);

    DrawText("Press [1] or [2] to Start", (int)VW / 2 - 120, VH - 100, 20, DARKGRAY);
}
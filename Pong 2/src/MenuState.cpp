#include "MenuState.hpp"
#include "StateManager.hpp"
#include "ClassicPongState.hpp"
#include "DifficultySelectState.hpp" // <--- NEW: Add this include
#include "raylib.h"

// Virtual constants
const float VW = 1280.0f;
const float VH = 720.0f;

void MenuState::Update(float dt) {
    // Key 1: Go directly to Classic Pong (no difficulty selection)
    if (IsKeyPressed(KEY_ONE)) {
        StateManager::Get().ChangeState(std::make_unique<ClassicPongState>());
    }

    // Key 2: Now goes to difficulty selection
    if (IsKeyPressed(KEY_TWO)) {
        // We changed from BreakoutState to DifficultySelectState
        StateManager::Get().ChangeState(std::make_unique<DifficultySelectState>());
    }
}

void MenuState::Draw() {
    // Clear background for menu
    ClearBackground(BLACK);

    // Main title
    DrawText("PONG MULTIVERSE", (int)(VW / 2 - 180), 180, 40, RAYWHITE);

    // Game options
    DrawText("[1] CLASSIC PONG (Side-to-Side)", (int)(VW / 2 - 170), 350, 20, GREEN);
    DrawText("[2] BREAKOUT MODE (Top-Down)", (int)(VW / 2 - 170), 390, 20, SKYBLUE);

    // Footer instructions
    DrawText("Press a key to select mode", (int)(VW / 2 - 110), 500, 15, GRAY);
    DrawText("VIRTUAL RES: 1280x720", 20, (int)(VH - 40), 15, DARKGRAY);
}
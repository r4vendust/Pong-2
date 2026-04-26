#include "MenuState.hpp"
#include "StateManager.hpp"
#include "ClassicPongState.hpp"
#include "DifficultySelectState.hpp" // <--- NOVO: Adicione este include
#include "raylib.h"

// Constantes Virtuais
const float VW = 1280.0f;
const float VH = 720.0f;

void MenuState::Update(float dt) {
    // Tecla 1: Vai direto para o Pong clássico (pois ele não tem dificuldade)
    if (IsKeyPressed(KEY_ONE)) {
        StateManager::Get().ChangeState(std::make_unique<ClassicPongState>());
    }

    // Tecla 2: AGORA VAI PARA A SELEÇÃO DE DIFICULDADE
    if (IsKeyPressed(KEY_TWO)) {
        // Mudamos de BreakoutState para DifficultySelectState
        StateManager::Get().ChangeState(std::make_unique<DifficultySelectState>());
    }
}

void MenuState::Draw() {
    // Fundo limpo para o menu
    ClearBackground(BLACK);

    // Título Principal
    DrawText("PONG MULTIVERSE", (int)(VW / 2 - 180), 180, 40, RAYWHITE);

    // Opções de Jogo
    DrawText("[1] CLASSIC PONG (Side-to-Side)", (int)(VW / 2 - 170), 350, 20, GREEN);
    DrawText("[2] BREAKOUT MODE (Top-Down)", (int)(VW / 2 - 170), 390, 20, SKYBLUE);

    // Instruções de rodapé
    DrawText("Press a key to select mode", (int)(VW / 2 - 110), 500, 15, GRAY);
    DrawText("VIRTUAL RES: 1280x720", 20, (int)(VH - 40), 15, DARKGRAY);
}
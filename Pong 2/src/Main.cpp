#include <raylib.h>
#include <raymath.h>
#include "StateManager.hpp"
#include "MenuState.hpp"
#include <algorithm>

// Constantes de Resolução Virtual
const int VIRT_WIDTH = 1280;
const int VIRT_HEIGHT = 720;

int main() {
    // Inicialização da Janela Real (Pode ser redimensionada)
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Pong Multiverse - Pro Version");
	InitAudioDevice();
    SetWindowMinSize(640, 360);

    // Criação do Canvas Virtual
    RenderTexture2D target = LoadRenderTexture(VIRT_WIDTH, VIRT_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    auto& stateManager = StateManager::Get();
    stateManager.ChangeState(std::make_unique<MenuState>());

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // 1. Cálculo da Escala para manter o Aspect Ratio
        float scale = std::min((float)GetScreenWidth() / VIRT_WIDTH, (float)GetScreenHeight() / VIRT_HEIGHT);

        // 2. Atualização da Lógica (Sempre baseada nos valores virtuais)
        stateManager.Update(dt);

        // 3. Renderização para a Textura Virtual
        BeginTextureMode(target);
        ClearBackground(BLACK);
        stateManager.Draw();
        EndTextureMode();

        // 4. Desenho Final na Tela Real (Escalonado e Centralizado)
        BeginDrawing();
        ClearBackground(DARKGRAY); // Cor das bordas

        // Origem e destino para centralização
        Rectangle sourceRec = { 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height };
        Rectangle destRec = {
            (GetScreenWidth() - ((float)VIRT_WIDTH * scale)) * 0.5f,
            (GetScreenHeight() - ((float)VIRT_HEIGHT * scale)) * 0.5f,
            (float)VIRT_WIDTH * scale,
            (float)VIRT_HEIGHT * scale
        };

        DrawTexturePro(target.texture, sourceRec, destRec, { 0, 0 }, 0.0f, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(target);
	CloseAudioDevice();
    CloseWindow();
    return 0;
}
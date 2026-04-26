#include <raylib.h>
#include <raymath.h>
#include "StateManager.hpp"
#include "MenuState.hpp"
#include <algorithm>

// Virtual resolution constants
const int VIRT_WIDTH = 1280;
const int VIRT_HEIGHT = 720;

int main() {
    // Initialize the real window (resizable)
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Pong Multiverse - Pro Version");
    InitAudioDevice();
    SetWindowMinSize(640, 360);

    // Create the virtual render target
    RenderTexture2D target = LoadRenderTexture(VIRT_WIDTH, VIRT_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    auto& stateManager = StateManager::Get();
    stateManager.ChangeState(std::make_unique<MenuState>());

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // 1. Calculate the scale to preserve the aspect ratio
        float scale = std::min((float)GetScreenWidth() / VIRT_WIDTH, (float)GetScreenHeight() / VIRT_HEIGHT);

        // 2. Update logic (always using virtual values)
        stateManager.Update(dt);

        // 3. Render to the virtual texture
        BeginTextureMode(target);
        ClearBackground(BLACK);
        stateManager.Draw();
        EndTextureMode();

        // 4. Final draw to the real screen (scaled and centered)
        BeginDrawing();
        ClearBackground(DARKGRAY); // Border color

        // Source and destination rects for centering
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
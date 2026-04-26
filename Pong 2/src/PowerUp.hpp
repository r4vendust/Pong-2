#pragma once
#include "raylib.h"

enum class PowerUpType { StrongBall, ExtraLife, WidePaddle };

struct PowerUp {
    Vector2 position;
    Vector2 velocity; // Mudamos de 'float speed' para 'Vector2 velocity'
    float radius;
    PowerUpType type;
    bool active;

    void Update(float dt) {
        if (active) {
            // Agora a posição é atualizada nos dois eixos
            position.x += velocity.x * dt;
            position.y += velocity.y * dt;
        }
    }

    void Draw() const {
        if (!active) return;

        Color col = (type == PowerUpType::StrongBall) ? GOLD :
            (type == PowerUpType::ExtraLife) ? RED : LIME;

        DrawCircleV(position, radius, col);
        DrawCircleLines((int)position.x, (int)position.y, (float)((int)radius + 2), WHITE);
    }
};
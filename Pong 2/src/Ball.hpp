#pragma once
#include "raylib.h"

struct Circle { Vector2 position; float radius; };

class Ball {
public:
    Vector2 position;
    Vector2 velocity;
    float radius;
    Color color;

    Ball(Vector2 pos, Vector2 vel, float rad, Color col);
    void Update(float dt);
    void Draw() const;
    void BounceX();
    void BounceY();
    void BouncePaddle(Rectangle paddle);
    void Reset(Vector2 pos, Vector2 vel);
    Circle GetCollisionCircle() const { return { position, radius }; }
};
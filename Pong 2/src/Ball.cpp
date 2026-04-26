#include "Ball.hpp"
#include "raymath.h"
#include <cmath>

Ball::Ball(Vector2 pos, Vector2 vel, float rad, Color col)
    : position(pos), velocity(vel), radius(rad), color(col) {
}

void Ball::Update(float dt) {
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;
}

void Ball::Draw() const { DrawCircleV(position, radius, color); }
void Ball::BounceX() { velocity.x *= -1; }
void Ball::BounceY() { velocity.y *= -1; }

void Ball::BouncePaddle(Rectangle paddle) {
    float relativeIntersectY = (paddle.y + (paddle.height / 2.0f)) - position.y;
    float normalizedIntersectY = (relativeIntersectY / (paddle.height / 2.0f));
    float bounceAngle = normalizedIntersectY * (75.0f * PI / 180.0f);

    float direction = (velocity.x > 0) ? -1.0f : 1.0f;
    float speed = Vector2Length(velocity) * 1.05f;

    velocity.x = direction * speed * cos(bounceAngle);
    velocity.y = speed * -sin(bounceAngle);
}

void Ball::Reset(Vector2 pos, Vector2 vel) { position = pos; velocity = vel; }
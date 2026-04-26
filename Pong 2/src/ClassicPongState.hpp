#pragma once
#include "State.hpp"
#include "raylib.h"

class ClassicPongState : public State {
public:
    ClassicPongState();
    virtual ~ClassicPongState(); // Destrutor para descarregar o áudio corretamente

    void Update(float dt) override;
    void Draw() override;

private:
    // Áudio
    Sound paddleHitSound;

    // Física da Bola
    Vector2 ballPos;
    Vector2 ballVel;
    float ballRadius;

    // Física dos Paddles
    Rectangle leftPaddle;
    Rectangle rightPaddle;
    float paddleSpeed;

    // Pontuação
    int leftScore;
    int rightScore;

    // Constantes de Tela
    const float screenW = 1280.0f;
    const float screenH = 720.0f;

    // Função auxiliar de desenho
    void DrawGradientPaddle(Rectangle rect);
};
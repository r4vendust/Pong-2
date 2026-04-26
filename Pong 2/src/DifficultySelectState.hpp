#pragma once
#include "State.hpp"
#include "BreakoutState.hpp" // Para acessar o enum Difficulty

class DifficultySelectState : public State {
public:
    void Update(float dt) override;
    void Draw() override;
};
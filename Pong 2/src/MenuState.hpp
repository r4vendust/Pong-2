#pragma once
#include "State.hpp"

class MenuState : public State {
public:
    MenuState() = default;
    ~MenuState() override = default;

    void Update(float dt) override;
    void Draw() override;
};
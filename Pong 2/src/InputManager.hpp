#pragma once
#include <raylib.h>
#include <unordered_map>

enum class InputAction {
    MoveUp, MoveDown, MoveLeft, MoveRight,
    AimUp, AimDown, Confirm, Back, Pause
};

class InputManager {
public:
    static InputManager& Get() {
        static InputManager instance;
        return instance;
    }

    void MapKey(InputAction action, KeyboardKey key) { m_keyMap[action] = key; }

    bool IsDown(InputAction action) const {
        auto it = m_keyMap.find(action);
        return (it != m_keyMap.end()) ? IsKeyDown(it->second) : false;
    }

    bool IsPressed(InputAction action) const {
        auto it = m_keyMap.find(action);
        return (it != m_keyMap.end()) ? IsKeyPressed(it->second) : false;
    }

    void InitDefaultBindings() {
        // Movimento Vertical (Pong Clássico)
        MapKey(InputAction::MoveUp, KEY_W);
        MapKey(InputAction::MoveDown, KEY_S);

        // MOVIMENTO HORIZONTAL (Modo Breakout) - FALTAVAM ESTAS DUAS LINHAS:
        MapKey(InputAction::MoveLeft, KEY_A);
        MapKey(InputAction::MoveRight, KEY_D);

        // Mira Tática (No seu código estão nas setas)
        MapKey(InputAction::AimUp, KEY_UP);
        MapKey(InputAction::AimDown, KEY_DOWN);

        MapKey(InputAction::Pause, KEY_P);
    }

private:
    InputManager() { InitDefaultBindings(); }
    std::unordered_map<InputAction, KeyboardKey> m_keyMap;
};
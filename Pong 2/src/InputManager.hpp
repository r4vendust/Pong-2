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
        // Vertical movement (Classic Pong)
        MapKey(InputAction::MoveUp, KEY_W);
        MapKey(InputAction::MoveDown, KEY_S);

        // Horizontal movement (Breakout mode) - these two bindings were missing:
        MapKey(InputAction::MoveLeft, KEY_A);
        MapKey(InputAction::MoveRight, KEY_D);

        // Tactical aim (in your code they're on the arrow keys)
        MapKey(InputAction::AimUp, KEY_UP);
        MapKey(InputAction::AimDown, KEY_DOWN);

        MapKey(InputAction::Pause, KEY_P);
    }

private:
    InputManager() { InitDefaultBindings(); }
    std::unordered_map<InputAction, KeyboardKey> m_keyMap;
};
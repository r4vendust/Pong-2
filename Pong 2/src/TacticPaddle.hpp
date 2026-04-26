#pragma once
#include "raylib.h"

enum class PaddleOrientation { Vertical, Horizontal };

class TacticPaddle {
public:
    Rectangle rect;
    float speed;
    Color baseColor, upLeftColor, downRightColor;
    PaddleOrientation orientation;

    TacticPaddle(float x, float y, float w, float h, float s, Color base, Color c1, Color c2, PaddleOrientation orient)
        : rect({ x, y, w, h }), speed(s), baseColor(base), upLeftColor(c1), downRightColor(c2), orientation(orient) {
    }

    Rectangle GetZone1() const {
        return (orientation == PaddleOrientation::Vertical)
            ? Rectangle{ rect.x, rect.y, rect.width, rect.height / 3.0f }
        : Rectangle{ rect.x, rect.y, rect.width / 3.0f, rect.height };
    }

    Rectangle GetCenterZone() const {
        return (orientation == PaddleOrientation::Vertical)
            ? Rectangle{ rect.x, rect.y + rect.height / 3.0f, rect.width, rect.height / 3.0f }
        : Rectangle{ rect.x + rect.width / 3.0f, rect.y, rect.width / 3.0f, rect.height };
    }

    Rectangle GetZone2() const {
        return (orientation == PaddleOrientation::Vertical)
            ? Rectangle{ rect.x, rect.y + 2.0f * (rect.height / 3.0f), rect.width, rect.height / 3.0f }
        : Rectangle{ rect.x + 2.0f * (rect.width / 3.0f), rect.y, rect.width / 3.0f, rect.height };
    }

    void Draw(bool aim1, bool aim2) const;
};
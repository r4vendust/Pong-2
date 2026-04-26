#include "TacticPaddle.hpp"

void TacticPaddle::Draw(bool aim1, bool aim2) const {
    DrawRectangleRec(GetZone1(), aim1 ? upLeftColor : baseColor);
    DrawRectangleRec(GetCenterZone(), baseColor);
    DrawRectangleRec(GetZone2(), aim2 ? downRightColor : baseColor);

    if (aim1 || aim2) DrawRectangleLinesEx(rect, 2, WHITE);
}
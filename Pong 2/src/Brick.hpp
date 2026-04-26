struct Brick {
    Rectangle rect;
    Color color;
    bool active;
    int health;

    void Draw() const {
        if (!active) return;

		// Draw the main block with varying alpha based on health
        float alpha = (health == 3) ? 1.0f : (health == 2) ? 0.7f : 0.4f;
        DrawRectangleRec(rect, Fade(color, alpha));
        DrawRectangleLinesEx(rect, 1, Fade(WHITE, 0.3f));

		// Draw the divisions of the 3 segments (subtle)
        float segmentW = rect.width / 3.0f;
        DrawLineV({ rect.x + segmentW, rect.y }, { rect.x + segmentW, rect.y + rect.height }, Fade(BLACK, 0.2f));
        DrawLineV({ rect.x + segmentW * 2, rect.y }, { rect.x + segmentW * 2, rect.y + rect.height }, Fade(BLACK, 0.2f));
    }
};
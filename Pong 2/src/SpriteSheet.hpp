#pragma once

#include <raylib.h>

struct SpriteSheet
{
	Texture2D texture;
	int rows;
	int cols;
	int frameWidth;
	int frameHeight;

	Rectangle GetSourceRec(int frameIndex) const
	{
		int x = (frameIndex % cols) * frameWidth;
		int y = (frameIndex / cols) * frameHeight;
		return { static_cast<float>(x), static_cast<float>(y), static_cast<float>(frameWidth), static_cast<float>(frameHeight) };
	}
};


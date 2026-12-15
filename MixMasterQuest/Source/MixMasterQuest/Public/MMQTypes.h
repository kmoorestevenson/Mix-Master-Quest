#pragma once

#include "CoreMinimal.h"

/**
 * Coordinate notes.
 *
 * The original game used glOrtho(0, 800, 600, 0): origin top-left, Y down, positions are a sprite's top-left corner.
 * Here, sprites live in the Paper2D XZ plane (X right, Z up, Y toward the camera) and an actor's location is the
 * sprite's center. The play area spans X 0..800 and Z 0..600, so:
 *
 *   UE.X = gl.x + width / 2
 *   UE.Z = 600 - gl.y - height / 2
 */
namespace MMQ
{
	constexpr float ScreenWidth = 800.f;
	constexpr float ScreenHeight = 600.f;

	inline FVector FromLegacyTopLeft(float X, float Y, float Width, float Height)
	{
		return FVector(X + Width * 0.5f, 0.f, ScreenHeight - Y - Height * 0.5f);
	}
}

#pragma once

#include "CoreMinimal.h"
#include "MMQSim.h"

/** Maps the game's fixed 800x600 screen onto the real viewport, scaled to fit and centered (letterboxed). */
struct FMMQView
{
	float Scale = 1.f;
	float OffsetX = 0.f;
	float OffsetY = 0.f;

	static FMMQView Make(float ViewportW, float ViewportH)
	{
		FMMQView V;
		V.Scale = FMath::Max(0.01f, FMath::Min(ViewportW / MMQ::ScreenW, ViewportH / MMQ::ScreenH));
		V.OffsetX = (ViewportW - MMQ::ScreenW * V.Scale) * 0.5f;
		V.OffsetY = (ViewportH - MMQ::ScreenH * V.Scale) * 0.5f;
		return V;
	}

	FVector2D ToGame(float ViewportX, float ViewportY) const
	{
		return FVector2D((ViewportX - OffsetX) / Scale, (ViewportY - OffsetY) / Scale);
	}

	/** Game-space X or Y edge to a whole viewport pixel, so neighbouring tiles share edges without seams. */
	float PixelX(float GameX) const { return FMath::RoundToFloat(OffsetX + GameX * Scale); }
	float PixelY(float GameY) const { return FMath::RoundToFloat(OffsetY + GameY * Scale); }
};

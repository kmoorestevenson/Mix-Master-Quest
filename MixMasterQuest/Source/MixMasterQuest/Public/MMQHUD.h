#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MMQHUD.generated.h"

/** Draws the game: the sprite list from the simulation, scaled from 800x600 to the window and letterboxed. */
UCLASS()
class MIXMASTERQUEST_API AMMQHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};

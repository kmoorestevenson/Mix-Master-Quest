#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MMQGameMode.generated.h"

/**
 * Game mode for Mix Master Quest. Replaces main() and the SDL game loop:
 * the engine owns the loop, and this class picks the pawn and the play area.
 *
 * Make a Blueprint subclass (BP_MMQGameMode) and set Default Pawn Class to your
 * BP_Player so the player gets its sprite.
 */
UCLASS()
class MIXMASTERQUEST_API AMMQGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMMQGameMode();

	/** Called by a chaser when it touches the player. Override in Blueprint to end a round, show UI, etc. */
	UFUNCTION(BlueprintNativeEvent, Category = "MMQ")
	void OnPlayerCaught(AActor* Chaser);
	virtual void OnPlayerCaught_Implementation(AActor* Chaser);
};

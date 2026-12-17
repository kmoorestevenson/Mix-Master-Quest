#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MMQPlayerController.generated.h"

/** Shows the mouse cursor (the end-of-level puzzle is drag and drop) and keeps keyboard input going to the game. */
UCLASS()
class MIXMASTERQUEST_API AMMQPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AMMQPlayerController();

protected:
	virtual void BeginPlay() override;
};

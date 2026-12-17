#include "MMQPlayerController.h"

AMMQPlayerController::AMMQPlayerController()
{
	bShowMouseCursor = true;
}

void AMMQPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(Mode);
}

#include "MMQGameMode.h"
#include "MMQPlayerPawn.h"
#include "MixMasterQuest.h"

AMMQGameMode::AMMQGameMode()
{
	DefaultPawnClass = AMMQPlayerPawn::StaticClass();
}

void AMMQGameMode::OnPlayerCaught_Implementation(AActor* Chaser)
{
	UE_LOG(LogMMQ, Log, TEXT("Player caught by %s"), *GetNameSafe(Chaser));
}

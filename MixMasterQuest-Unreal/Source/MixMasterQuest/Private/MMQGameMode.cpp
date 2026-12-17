#include "MMQGameMode.h"

#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MMQHUD.h"
#include "MMQPlayerController.h"
#include "MMQTextureCache.h"
#include "MMQView.h"
#include "MixMasterQuest.h"
#include "Sound/SoundBase.h"

AMMQGameMode::AMMQGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bTickEvenWhenPaused = true;

	DefaultPawnClass = nullptr;
	PlayerControllerClass = AMMQPlayerController::StaticClass();
	HUDClass = AMMQHUD::StaticClass();

	for (int32 I = 0; I <= 5; ++I)
	{
		const FString Path = FString::Printf(TEXT("/Game/Music/Track%d.Track%d"), I, I);
		MusicTracks.Add(TSoftObjectPtr<USoundBase>(FSoftObjectPath(Path)));
	}
}

void AMMQGameMode::BeginPlay()
{
	Super::BeginPlay();

	Textures = NewObject<UMMQTextureCache>(this);
	Textures->Initialize(SpriteDirectory);

	Sim = MakeUnique<MMQ::FSim>(static_cast<uint32>(FPlatformTime::Cycles()));
	Sim->BuildDrawList(DrawList);
}

UTexture2D* AMMQGameMode::GetTexture(const std::string& Name)
{
	return Textures ? Textures->Get(UTF8_TO_TCHAR(Name.c_str())) : nullptr;
}

void AMMQGameMode::PollInput()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC)
	{
		return;
	}

	// Held keys: latest state wins.
	Pending.Left = PC->IsInputKeyDown(EKeys::Left);
	Pending.Right = PC->IsInputKeyDown(EKeys::Right);
	Pending.Jump = PC->IsInputKeyDown(EKeys::SpaceBar);
	Pending.Punch = PC->IsInputKeyDown(EKeys::D);
	Pending.Shoot = PC->IsInputKeyDown(EKeys::F);

	// Presses: kept until the next simulation step uses them.
	Pending.UpPressed |= PC->WasInputKeyJustPressed(EKeys::Up);
	Pending.DownPressed |= PC->WasInputKeyJustPressed(EKeys::Down);
	Pending.EnterPressed |= PC->WasInputKeyJustPressed(EKeys::Enter);
	Pending.SpacePressed |= PC->WasInputKeyJustPressed(EKeys::SpaceBar);
	Pending.PausePressed |= PC->WasInputKeyJustPressed(EKeys::P);
	Pending.QuitPressed |= PC->WasInputKeyJustPressed(EKeys::Escape);
	Pending.MousePressed |= PC->WasInputKeyJustPressed(EKeys::LeftMouseButton);
	Pending.MouseReleased |= PC->WasInputKeyJustReleased(EKeys::LeftMouseButton);

	float MouseX, MouseY;
	int32 ViewW, ViewH;
	PC->GetViewportSize(ViewW, ViewH);
	if (ViewW > 0 && ViewH > 0 && PC->GetMousePosition(MouseX, MouseY))
	{
		const FVector2D Game = FMMQView::Make(static_cast<float>(ViewW), static_cast<float>(ViewH)).ToGame(MouseX, MouseY);
		Pending.MouseX = Game.X;
		Pending.MouseY = Game.Y;
	}
}

void AMMQGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Sim)
	{
		return;
	}

	PollInput();

	// Fixed 30 Hz steps, as the original's tuning assumes. Cap catch-up after a hitch.
	Accumulator = FMath::Min(Accumulator + DeltaSeconds, 0.25f);
	while (Accumulator >= MMQ::StepSeconds)
	{
		Sim->Step(Pending);
		Accumulator -= MMQ::StepSeconds;

		const MMQ::FInput Held = Pending;
		Pending = MMQ::FInput();
		Pending.Left = Held.Left;
		Pending.Right = Held.Right;
		Pending.Jump = Held.Jump;
		Pending.Punch = Held.Punch;
		Pending.Shoot = Held.Shoot;
		Pending.MouseX = Held.MouseX;
		Pending.MouseY = Held.MouseY;
	}

	Sim->BuildDrawList(DrawList);
	UpdateMusic();

	if (Sim->WantsQuit())
	{
		Sim.Reset();
		UKismetSystemLibrary::QuitGame(this, GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit, false);
	}
}

void AMMQGameMode::UpdateMusic()
{
	const int32 Wanted = Sim->DesiredTrack();
	if (Wanted == PlayingTrack)
	{
		return;
	}
	PlayingTrack = Wanted;

	if (Music)
	{
		Music->Stop();
		Music = nullptr;
	}
	if (!MusicTracks.IsValidIndex(Wanted))
	{
		return;
	}

	USoundBase* Sound = MusicTracks[Wanted].LoadSynchronous();
	if (!Sound)
	{
		if (!WarnedTracks.Contains(Wanted))
		{
			WarnedTracks.Add(Wanted);
			UE_LOG(LogMMQ, Warning, TEXT("No music for track %d (%s). See MixMasterQuest/README.md."), Wanted, *MusicTracks[Wanted].ToString());
		}
		return;
	}
	Music = UGameplayStatics::SpawnSound2D(this, Sound, MusicVolume);
}

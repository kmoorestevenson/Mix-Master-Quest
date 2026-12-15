#include "MMQChaser.h"

#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "MMQGameMode.h"
#include "MMQPlayerPawn.h"
#include "PaperSpriteComponent.h"

AMMQChaser::AMMQChaser()
{
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(24.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Collision->SetGenerateOverlapEvents(true);
	RootComponent = Collision;

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Collision);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Collision->OnComponentBeginOverlap.AddDynamic(this, &AMMQChaser::HandleOverlap);
}

void AMMQChaser::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const AMMQPlayerPawn* Player = Cast<AMMQPlayerPawn>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Player)
	{
		return;
	}

	const FVector Location = GetActorLocation();
	const float Step = ChaseSpeed * DeltaSeconds;
	FVector Next = Location;

	const FVector2D Mirrored = Player->GetAppliedMoveDirection();
	if (bMirrorPlayerMovement && !Mirrored.IsZero())
	{
		Next.X += Mirrored.X * Step;
		Next.Z += Mirrored.Y * Step;
	}
	else
	{
		// The eight branches of the original chase reduce to: step toward the player on each axis.
		// Clamp the step so the chaser lands on the player instead of jittering past it.
		const FVector Target = Player->GetActorLocation();
		Next.X += FMath::Clamp(Target.X - Location.X, -Step, Step);
		Next.Z += FMath::Clamp(Target.Z - Location.Z, -Step, Step);
	}

	FVector2D HalfExtent = FVector2D::ZeroVector;
	if (Sprite && Sprite->GetSprite())
	{
		HalfExtent = FVector2D(Sprite->Bounds.BoxExtent.X, Sprite->Bounds.BoxExtent.Z);
	}
	Next.X = FMath::Clamp(Next.X, PlayArea.Min.X + HalfExtent.X, FMath::Max(PlayArea.Min.X + HalfExtent.X, PlayArea.Max.X - HalfExtent.X));
	Next.Z = FMath::Clamp(Next.Z, PlayArea.Min.Y + HalfExtent.Y, FMath::Max(PlayArea.Min.Y + HalfExtent.Y, PlayArea.Max.Y - HalfExtent.Y));
	Next.Y = 0.f;

	SetActorLocation(Next, true);
}

void AMMQChaser::HandleOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APawn* Player = Cast<AMMQPlayerPawn>(OtherActor);
	if (!Player)
	{
		return;
	}

	OnCaughtPlayer(Player);
	if (AMMQGameMode* GameMode = Cast<AMMQGameMode>(UGameplayStatics::GetGameMode(this)))
	{
		GameMode->OnPlayerCaught(this);
	}
}

#include "MMQPlayerPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MMQTypes.h"
#include "PaperSpriteComponent.h"

namespace
{
	// Not const: UPaperSpriteComponent::GetSprite() is non-const in UE 5.8.
	FVector2D SpriteHalfExtentXZ(UPaperSpriteComponent* Sprite)
	{
		if (Sprite && Sprite->GetSprite())
		{
			const FVector Extent = Sprite->Bounds.BoxExtent;
			return FVector2D(Extent.X, Extent.Z);
		}
		return FVector2D::ZeroVector;
	}

	FVector ClampToPlayArea(const FVector& Location, const FBox2D& Area, const FVector2D& HalfExtent)
	{
		FVector Result = Location;
		Result.X = FMath::Clamp(Result.X, Area.Min.X + HalfExtent.X, FMath::Max(Area.Min.X + HalfExtent.X, Area.Max.X - HalfExtent.X));
		Result.Z = FMath::Clamp(Result.Z, Area.Min.Y + HalfExtent.Y, FMath::Max(Area.Min.Y + HalfExtent.Y, Area.Max.Y - HalfExtent.Y));
		Result.Y = 0.f;
		return Result;
	}
}

AMMQPlayerPawn::AMMQPlayerPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(24.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Collision->SetGenerateOverlapEvents(true);
	RootComponent = Collision;

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Collision);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// The camera stays put while the pawn moves, like the original fixed window.
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Collision);
	Camera->SetUsingAbsoluteLocation(true);
	Camera->SetUsingAbsoluteRotation(true);
	Camera->SetWorldLocation(FVector(MMQ::ScreenWidth * 0.5f, 1000.f, MMQ::ScreenHeight * 0.5f));
	Camera->SetWorldRotation(FRotator(0.f, -90.f, 0.f)); // Look down -Y at the XZ plane.
	Camera->ProjectionMode = ECameraProjectionMode::Orthographic;
	Camera->OrthoWidth = MMQ::ScreenWidth;
	Camera->SetAspectRatio(MMQ::ScreenWidth / MMQ::ScreenHeight);
	Camera->bConstrainAspectRatio = true;
}

void AMMQPlayerPawn::BeginPlay()
{
	Super::BeginPlay();
	SetActorLocation(ClampToPlayArea(GetActorLocation(), PlayArea, SpriteHalfExtentXZ(Sprite)));
}

void AMMQPlayerPawn::CreateDefaultInputIfNeeded()
{
	if (!MoveAction)
	{
		MoveAction = NewObject<UInputAction>(this, TEXT("IA_Move"));
		MoveAction->ValueType = EInputActionValueType::Axis2D;
	}
	if (!QuitAction)
	{
		QuitAction = NewObject<UInputAction>(this, TEXT("IA_Quit"));
		QuitAction->ValueType = EInputActionValueType::Boolean;
	}
	if (InputMapping)
	{
		return;
	}

	InputMapping = NewObject<UInputMappingContext>(this, TEXT("IMC_Default"));

	// Keys produce +X by default. Negate flips the sign; swizzle moves the value onto Y (up).
	auto MapDirection = [this](const FKey& Key, bool bVertical, bool bNegative)
	{
		FEnhancedActionKeyMapping& Mapping = InputMapping->MapKey(MoveAction, Key);
		if (bVertical)
		{
			UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(InputMapping);
			Swizzle->Order = EInputAxisSwizzle::YXZ;
			Mapping.Modifiers.Add(Swizzle);
		}
		if (bNegative)
		{
			Mapping.Modifiers.Add(NewObject<UInputModifierNegate>(InputMapping));
		}
	};

	MapDirection(EKeys::Right, false, false);
	MapDirection(EKeys::Left, false, true);
	MapDirection(EKeys::Up, true, false);
	MapDirection(EKeys::Down, true, true);
	MapDirection(EKeys::D, false, false);
	MapDirection(EKeys::A, false, true);
	MapDirection(EKeys::W, true, false);
	MapDirection(EKeys::S, true, true);

	FEnhancedActionKeyMapping& Stick = InputMapping->MapKey(MoveAction, EKeys::Gamepad_Left2D);
	Stick.Modifiers.Add(NewObject<UInputModifierDeadZone>(InputMapping));

	InputMapping->MapKey(QuitAction, EKeys::Escape);
}

void AMMQPlayerPawn::PawnClientRestart()
{
	Super::PawnClientRestart();

	CreateDefaultInputIfNeeded();
	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMapping, 0);
		}
	}
}

void AMMQPlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	CreateDefaultInputIfNeeded();
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMMQPlayerPawn::OnMove);
		Input->BindAction(MoveAction, ETriggerEvent::Completed, this, &AMMQPlayerPawn::OnMoveReleased);
		Input->BindAction(QuitAction, ETriggerEvent::Started, this, &AMMQPlayerPawn::OnQuit);
	}
}

void AMMQPlayerPawn::OnMove(const FInputActionValue& Value)
{
	RawMoveInput = Value.Get<FVector2D>();
}

void AMMQPlayerPawn::OnMoveReleased(const FInputActionValue& Value)
{
	RawMoveInput = FVector2D::ZeroVector;
}

void AMMQPlayerPawn::OnQuit(const FInputActionValue& Value)
{
	UKismetSystemLibrary::QuitGame(this, Cast<APlayerController>(GetController()), EQuitPreference::Quit, false);
}

void AMMQPlayerPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	FVector2D Direction = FVector2D::ZeroVector;
	if (bSingleAxisMovement)
	{
		// Same priority as the if/else chain in move(): Left, Right, Up, Down.
		if (RawMoveInput.X < -KINDA_SMALL_NUMBER)      { Direction.X = -1.f; }
		else if (RawMoveInput.X > KINDA_SMALL_NUMBER)  { Direction.X = 1.f; }
		else if (RawMoveInput.Y > KINDA_SMALL_NUMBER)  { Direction.Y = 1.f; }
		else if (RawMoveInput.Y < -KINDA_SMALL_NUMBER) { Direction.Y = -1.f; }
	}
	else
	{
		Direction = RawMoveInput.GetClampedToMaxSize(1.f);
	}

	const FVector Current = GetActorLocation();
	const FVector Desired = Current + FVector(Direction.X, 0.f, Direction.Y) * MoveSpeed * DeltaSeconds;
	const FVector Clamped = ClampToPlayArea(Desired, PlayArea, SpriteHalfExtentXZ(Sprite));
	SetActorLocation(Clamped, true);

	// Report only the axes that actually moved, so the chaser stops mirroring at the edges like the original.
	AppliedMoveDirection = FVector2D(
		FMath::IsNearlyEqual(Clamped.X, Current.X) ? 0.f : FMath::Sign(Direction.X),
		FMath::IsNearlyEqual(Clamped.Z, Current.Z) ? 0.f : FMath::Sign(Direction.Y));
}

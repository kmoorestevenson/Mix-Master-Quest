#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MMQPlayerPawn.generated.h"

class UCameraComponent;
class USphereComponent;
class UPaperSpriteComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * The player sprite. Port of spritePos and the arrow-key half of move() in src/Main.c.
 *
 * Input actions and the mapping context are built in code at startup (arrows, WASD, gamepad stick, Esc), so the
 * game runs without any input assets. Assign your own assets to the properties below to override them.
 */
UCLASS()
class MIXMASTERQUEST_API AMMQPlayerPawn : public APawn
{
	GENERATED_BODY()

public:
	AMMQPlayerPawn();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Direction actually applied this frame (each axis -1, 0 or 1). The chaser mirrors this. */
	UFUNCTION(BlueprintPure, Category = "MMQ")
	FVector2D GetAppliedMoveDirection() const { return AppliedMoveDirection; }

	/** Units (pixels) per second. The original moved 2 px per frame at ~60 fps, about 120 px/s. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MMQ|Movement")
	float MoveSpeed = 120.f;

	/**
	 * Original behaviour: only one arrow key counts at a time, in the order Left, Right, Up, Down.
	 * Turn off for free 8-way movement.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MMQ|Movement")
	bool bSingleAxisMovement = true;

	/** Play area in XZ (X right, Z up). The sprite is kept fully inside it. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MMQ|Movement")
	FBox2D PlayArea = FBox2D(FVector2D(0.f, 0.f), FVector2D(800.f, 600.f));

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MMQ")
	TObjectPtr<USphereComponent> Collision;

	/** Set the sprite asset on this component in your Blueprint subclass. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MMQ")
	TObjectPtr<UPaperSpriteComponent> Sprite;

	/** Fixed orthographic camera framing the 800x600 play area, like the original window. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MMQ")
	TObjectPtr<UCameraComponent> Camera;

	/** Optional overrides. Left empty, defaults are created in code. */
	UPROPERTY(EditAnywhere, Category = "MMQ|Input")
	TObjectPtr<UInputMappingContext> InputMapping;

	UPROPERTY(EditAnywhere, Category = "MMQ|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = "MMQ|Input")
	TObjectPtr<UInputAction> QuitAction;

protected:
	virtual void BeginPlay() override;
	virtual void PawnClientRestart() override;

private:
	void CreateDefaultInputIfNeeded();
	void OnMove(const FInputActionValue& Value);
	void OnMoveReleased(const FInputActionValue& Value);
	void OnQuit(const FInputActionValue& Value);

	FVector2D RawMoveInput = FVector2D::ZeroVector;
	FVector2D AppliedMoveDirection = FVector2D::ZeroVector;
};

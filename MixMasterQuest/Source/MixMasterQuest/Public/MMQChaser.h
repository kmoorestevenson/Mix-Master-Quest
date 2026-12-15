#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MMQChaser.generated.h"

class USphereComponent;
class UPaperSpriteComponent;

/**
 * The chasing sprite. Port of sprite2Pos and the chase half of move() in src/Main.c.
 * Place a Blueprint subclass (BP_Chaser, with its sprite set) in the level.
 */
UCLASS()
class MIXMASTERQUEST_API AMMQChaser : public AActor
{
	GENERATED_BODY()

public:
	AMMQChaser();

	virtual void Tick(float DeltaSeconds) override;

	/** Units (pixels) per second. Half the player's speed, as in the original. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MMQ|Movement")
	float ChaseSpeed = 60.f;

	/**
	 * Original behaviour: while the player moves, the chaser copies the player's direction instead of chasing.
	 * Turn off to always chase.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MMQ|Movement")
	bool bMirrorPlayerMovement = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MMQ|Movement")
	FBox2D PlayArea = FBox2D(FVector2D(0.f, 0.f), FVector2D(800.f, 600.f));

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MMQ")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MMQ")
	TObjectPtr<UPaperSpriteComponent> Sprite;

	/** Fires once each time the chaser starts touching the player. */
	UFUNCTION(BlueprintImplementableEvent, Category = "MMQ")
	void OnCaughtPlayer(APawn* Player);

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};

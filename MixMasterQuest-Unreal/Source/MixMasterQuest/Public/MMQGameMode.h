#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MMQSim.h"
#include "MMQGameMode.generated.h"

class UAudioComponent;
class USoundBase;
class UTexture2D;
class UMMQTextureCache;

/**
 * Runs Mix Master Quest. Replaces main() and the SDL game loop in src/Main.c:
 * polls the keyboard and mouse, steps the gameplay simulation (MMQ::FSim) at the original's fixed 30 Hz,
 * plays the music it asks for, and hands its sprite list to AMMQHUD to draw.
 */
UCLASS(Config = Game)
class MIXMASTERQUEST_API AMMQGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMMQGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** No pawn: the whole game is drawn by the HUD, like the original's 2D renderer. */
	virtual void RestartPlayer(AController* NewPlayer) override {}

	const std::vector<MMQ::FDrawCmd>& GetDrawList() const { return DrawList; }
	UTexture2D* GetTexture(const std::string& Name);

	/**
	 * Music, by track number: 0 is the original song (puzzle screen), 1 to 5 play when the matching record is
	 * picked up. Import the songs as Sound Waves and point these at them.
	 */
	UPROPERTY(EditAnywhere, Config, Category = "MMQ|Music")
	TArray<TSoftObjectPtr<USoundBase>> MusicTracks;

	UPROPERTY(EditAnywhere, Config, Category = "MMQ|Music")
	float MusicVolume = 1.f;

	/** Optional folder holding the .tga sprites. Empty means Content/LegacyAssets, then ../assets. */
	UPROPERTY(EditAnywhere, Config, Category = "MMQ|Assets")
	FString SpriteDirectory;

private:
	void PollInput();
	void UpdateMusic();

	TUniquePtr<MMQ::FSim> Sim;
	MMQ::FInput Pending;
	float Accumulator = 0.f;
	std::vector<MMQ::FDrawCmd> DrawList;

	UPROPERTY(Transient)
	TObjectPtr<UMMQTextureCache> Textures;

	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> Music;

	int32 PlayingTrack = -1;
	TSet<int32> WarnedTracks;
};

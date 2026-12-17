#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "MMQTextureCache.generated.h"

class UTexture2D;

/**
 * Loads the original game's .tga files straight from disk at runtime, by file name, so all 340 sprites and
 * tiles work without importing them one by one. Textures use nearest filtering to keep the pixel-art look.
 */
UCLASS()
class MIXMASTERQUEST_API UMMQTextureCache : public UObject
{
	GENERATED_BODY()

public:
	/** Picks the first folder that exists: Override, Content/LegacyAssets, then the repo's ../assets. */
	void Initialize(const FString& OverrideDir);

	/** Name is the file name without ".tga", e.g. "Still1" or "building[0][3]". Returns null if missing. */
	UTexture2D* Get(const FString& Name);

	const FString& GetDirectory() const { return Directory; }

private:
	UPROPERTY(Transient)
	TMap<FString, TObjectPtr<UTexture2D>> Cache;

	TSet<FString> Missing;
	FString Directory;
};

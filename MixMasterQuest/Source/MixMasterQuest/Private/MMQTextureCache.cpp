#include "MMQTextureCache.h"

#include "Engine/Texture2D.h"
#include "HAL/FileManager.h"
#include "ImageUtils.h"
#include "Misc/Paths.h"
#include "MixMasterQuest.h"

void UMMQTextureCache::Initialize(const FString& OverrideDir)
{
	TArray<FString> Candidates;
	if (!OverrideDir.IsEmpty())
	{
		Candidates.Add(FPaths::IsRelative(OverrideDir) ? FPaths::Combine(FPaths::ProjectDir(), OverrideDir) : OverrideDir);
	}
	Candidates.Add(FPaths::Combine(FPaths::ProjectContentDir(), TEXT("LegacyAssets")));
	Candidates.Add(FPaths::Combine(FPaths::ProjectDir(), TEXT(".."), TEXT("assets")));

	for (FString Dir : Candidates)
	{
		FPaths::NormalizeDirectoryName(Dir);
		FPaths::CollapseRelativeDirectories(Dir);
		if (IFileManager::Get().DirectoryExists(*Dir))
		{
			Directory = Dir;
			UE_LOG(LogMMQ, Log, TEXT("Loading sprites from %s"), *Directory);
			return;
		}
	}

	UE_LOG(LogMMQ, Error, TEXT("Could not find the game's sprites. Looked in: %s"), *FString::Join(Candidates, TEXT(", ")));
}

UTexture2D* UMMQTextureCache::Get(const FString& Name)
{
	if (TObjectPtr<UTexture2D>* Found = Cache.Find(Name))
	{
		return *Found;
	}
	if (Missing.Contains(Name) || Directory.IsEmpty())
	{
		return nullptr;
	}

	const FString Path = FPaths::Combine(Directory, Name + TEXT(".tga"));
	UTexture2D* Texture = FImageUtils::ImportFileAsTexture2D(Path);
	if (!Texture)
	{
		UE_LOG(LogMMQ, Warning, TEXT("Missing sprite %s"), *Path);
		Missing.Add(Name);
		return nullptr;
	}

	Texture->Filter = TF_Nearest;
	Texture->LODGroup = TEXTUREGROUP_Pixels2D;
	Texture->UpdateResource();
	Cache.Add(Name, Texture);
	return Texture;
}

// Scientific Ways

#include "Framework/IDLevelScriptActor.h"

AIDLevelScriptActor::AIDLevelScriptActor()
{

}

void AIDLevelScriptActor::PreInitializeComponents() // AActor
{
	Super::PreInitializeComponents();
}

void AIDLevelScriptActor::BeginPlay() // AActor
{
	Super::BeginPlay();
}

//~ Begin Levels
void AIDLevelScriptActor::LoadStreamLevelArraySync(const UObject* InWCO, const TArray<TSoftObjectPtr<UWorld>>& InLevelArray, bool bInMakeVisibleAfterLoad)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(InWCO, EGetWorldErrorMode::LogAndReturnNull))
	{
		int32 UUID = 0;
		for (const TSoftObjectPtr<UWorld> SampleLevel : InLevelArray)
		{
			FLatentActionInfo LatentActionInfo;
			LatentActionInfo.CallbackTarget = this;
			LatentActionInfo.UUID = UUID;
			UGameplayStatics::LoadStreamLevelBySoftObjectPtr(World, SampleLevel, bInMakeVisibleAfterLoad, false, LatentActionInfo);
			UUID++;
		}
		World->FlushLevelStreaming();
	}
}

void AIDLevelScriptActor::UnLoadStreamLevelArraySync(const UObject* InWCO, const TArray<TSoftObjectPtr<UWorld>>& InLevelArray)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(InWCO, EGetWorldErrorMode::LogAndReturnNull))
	{
		int32 UUID = 0;
		for (const TSoftObjectPtr<UWorld> SampleLevel : InLevelArray)
		{
			FLatentActionInfo LatentActionInfo;
			LatentActionInfo.CallbackTarget = this;
			LatentActionInfo.UUID = UUID;
			UGameplayStatics::UnloadStreamLevelBySoftObjectPtr(World, SampleLevel, LatentActionInfo, false);
			UUID++;
		}
		World->FlushLevelStreaming();
	}
}
//~ End Levels

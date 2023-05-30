// Scientific Ways

#include "Framework/Architect.h"

#include "Framework/IDGameMode.h"
#include "Framework/ArchitectFunctionLibrary.h"

#include "Procedural/SafeZoneActor.h"
#include "Procedural/AreaSquareBase.h"

AArchitect::AArchitect()
{
	PrimaryActorTick.bCanEverTick = false;

	SetCanBeDamaged(false);

	bNetLoadOnClient = false;

	SetReplicates(false);

	SetReplicatingMovement(false);
}

void AArchitect::GenerateArea(const FName& InAreaType, const int32 InSeed)
{
	check(AreaTypeDataTable);

	const FAreaTypeData* AreaTypeData = AreaTypeDataTable->FindRow<FAreaTypeData>(InAreaType, FString());

	check(AreaTypeData);

	UArchitectFunctionLibrary::Initialize(this, InSeed);

	UArchitectFunctionLibrary::SetupSquareData(AreaTypeData->AreaMinMaxSizeX, AreaTypeData->AreaMinMaxSizeY);

	UArchitectFunctionLibrary::GenerateSquareRecursive(AreaTypeData, SquareMapInfo.CurrentSafezoneCoords, INDEX_NONE);
}

FName AArchitect::GetSafeZoneType(const bool bForNextSafeZone) const
{
	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	const TArray<FName>& StageArray = IDGameMode->GetStageArray();

	int32 CurrentStageIndex = IDGameMode->GetCurrentProceduralStageIndex();

	FString PreviousAreaType;

	FString NextAreaType;

	if (bForNextSafeZone)
	{
		check(StageArray.IsValidIndex(CurrentStageIndex) && StageArray.IsValidIndex(CurrentStageIndex + 1));

		PreviousAreaType = StageArray[CurrentStageIndex].ToString();

		NextAreaType = StageArray[CurrentStageIndex + 1].ToString();
	}
	else
	{
		PreviousAreaType = CurrentStageIndex == 0 ? TEXT("None") : StageArray[CurrentStageIndex - 1].ToString();

		NextAreaType = StageArray[CurrentStageIndex].ToString();
	}
	return FName(PreviousAreaType + TEXT("To") + NextAreaType);
}

void AArchitect::DestroyArea()
{
	for (FSquareInfo& SquareInfo : SquareInfoArray)
	{
		if (SquareInfo.AreaSquareActor)
		{
			SquareInfo.AreaSquareActor->Destroy();
		}
	}
	if (CurrentSafeZoneActor)
	{
		CurrentSafeZoneActor->Destroy();

		CurrentSafeZoneActor = nullptr;
	}
	if (NextSafeZoneActor)
	{
		NextSafeZoneActor->Destroy();

		NextSafeZoneActor = nullptr;
	}
}

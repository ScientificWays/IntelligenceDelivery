// Scientific Ways

#include "Framework/ArchitectFunctionLibrary.h"

#include "Framework/Architect.h"
#include "Framework/IDGameMode.h"

#include "Gameplay/AI/IDNavigationSystem.h"

#include "Procedural/SafeZoneActor.h"
#include "Procedural/AreaSquareBase.h"

AArchitect* UArchitectFunctionLibrary::Architect = nullptr;

FRandomStream UArchitectFunctionLibrary::GenerationStream = FRandomStream();

void UArchitectFunctionLibrary::Initialize(AArchitect* InArchitect, int32 InSeed)
{
	Architect = InArchitect;

	GenerationStream.Initialize(InSeed);
}

void UArchitectFunctionLibrary::SetupSquareData(const FIntPoint& AreaMinMaxSizeX, const FIntPoint& AreaMinMaxSizeY)
{
	AIDGameMode* IDGameMode = Architect->GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	FSquareMapInfo& SquareMapInfo = Architect->SquareMapInfo;

	TArray<FSquareInfo>& SquareInfoArray = Architect->SquareInfoArray;

	const int32 SizeX = GenerationStream.RandRange(AreaMinMaxSizeX.X, AreaMinMaxSizeX.Y);

	const int32 SizeY = GenerationStream.RandRange(AreaMinMaxSizeY.X, AreaMinMaxSizeY.Y);

	check(SizeX > 0 && SizeY > 0);

	SquareMapInfo.Size = FIntPoint(SizeX, SizeY);

	SquareMapInfo.CurrentSafezoneCoords = {0, GenerationStream.RandRange(0, SizeY - 1)};

	if (IDGameMode->IsLastProceduralStage())
	{
		check(SizeX > 3);

		SquareMapInfo.NextSafezoneCoords = {SizeX - 3, GenerationStream.RandRange(0, SizeY - 1)};
	}
	else
	{
		SquareMapInfo.NextSafezoneCoords = {SizeX - 1, GenerationStream.RandRange(0, SizeY - 1)};
	}
	SquareInfoArray.Init(FSquareInfo(), SquareMapInfo.Size.X * SquareMapInfo.Size.Y);

	for (int32 x = 0; x < SquareMapInfo.Size.X; ++x)
	{
		for (int32 y = 0; y < SquareMapInfo.Size.Y; ++y)
		{
			SquareInfoArray[x * SquareMapInfo.Size.Y + y].Coords = {x, y};
		}
	}
}

void UArchitectFunctionLibrary::GenerateSquareRecursive(const FAreaTypeData* InAreaTypeData, const FIntPoint& InCoords, const int32 InResolveDirection)
{
	AIDGameMode* IDGameMode = Architect->GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	FSquareMapInfo& SquareMapInfo = Architect->SquareMapInfo;

	TArray<FSquareInfo>& SquareInfoArray = Architect->SquareInfoArray;

	const int32 SquareIndex = InCoords.X * SquareMapInfo.Size.Y + InCoords.Y;

	FSquareInfo& SquareInfo = SquareInfoArray[SquareIndex];

	SquareInfo.bFinale = IDGameMode->IsLastProceduralStage();

	SquareInfo.PreviousResolveDirection = InResolveDirection;

	const bool bHasSquareTop = InCoords.Y + 1 < SquareMapInfo.Size.Y;

	const bool bHasSquareRight = InCoords.X + 1 < SquareMapInfo.Size.X;

	const bool bHasSquareBottom = InCoords.Y > 0;

	const bool bHasSquareLeft = InCoords.X > 0;

	TArray<int32> PossibleResolveDirections;

	if (SquareInfo.PreviousResolveDirection == RESOLVE_TOP)
	{
		SquareInfo.PreviousAreaSquare = SquareInfoArray[SquareIndex - 1].AreaSquareActor;
	}
	if (SquareInfo.PreviousResolveDirection == RESOLVE_RIGHT)
	{
		SquareInfo.PreviousAreaSquare = SquareInfoArray[SquareIndex - SquareMapInfo.Size.Y].AreaSquareActor;
	}
	if (SquareInfo.PreviousResolveDirection == RESOLVE_BOTTOM)
	{
		SquareInfo.PreviousAreaSquare = SquareInfoArray[SquareIndex + 1].AreaSquareActor;
	}
	if (InCoords != SquareMapInfo.NextSafezoneCoords)
	{
		const bool bSafeZoneX = InCoords.X == SquareMapInfo.NextSafezoneCoords.X;

		const bool bAboveNextSafezone = InCoords.Y > SquareMapInfo.NextSafezoneCoords.Y;

		const bool bBelowNextSafezone = InCoords.Y < SquareMapInfo.NextSafezoneCoords.Y;

		if ((!bSafeZoneX || !bAboveNextSafezone) && bHasSquareTop && !SquareInfoArray[SquareIndex + 1].AreaSquareActor)
		{
			PossibleResolveDirections.Add(RESOLVE_TOP);
		}
		if (!bSafeZoneX && bHasSquareRight && !SquareInfoArray[SquareIndex + SquareMapInfo.Size.Y].AreaSquareActor)
		{
			PossibleResolveDirections.Add(RESOLVE_RIGHT);
		}
		if ((!bSafeZoneX || !bBelowNextSafezone) && bHasSquareBottom && !SquareInfoArray[SquareIndex - 1].AreaSquareActor)
		{
			PossibleResolveDirections.Add(RESOLVE_BOTTOM);
		}
	}
	SquareInfo.Seed = GenerationStream.GetUnsignedInt();

	if (PossibleResolveDirections.Num())
	{
		int32 FinalResolveDirection = PossibleResolveDirections[GenerationStream.RandRange(0, PossibleResolveDirections.Num() - 1)];

		SquareInfo.NextResolveDirection = FinalResolveDirection;
	}
	else
	{
		SquareInfo.NextResolveDirection = INDEX_NONE;
	}
	SquareInfo.AreaSquareActor = Architect->GetWorld()->SpawnActor<AAreaSquareBase>(InAreaTypeData->AreaSquareClass);

	if (SquareInfo.PreviousAreaSquare)
	{
		SquareInfo.PreviousAreaSquare->SquareInfo.NextAreaSquare = SquareInfo.AreaSquareActor;
	}
	FVector SquareOffset = {InCoords.X * SquareInfo.AreaSquareActor->GetSquareSize(), InCoords.Y * SquareInfo.AreaSquareActor->GetSquareSize(), 0};

	SquareInfo.AreaSquareActor->AddActorWorldOffset(SquareOffset);

	SquareInfo.AreaSquareActor->Initialize(SquareInfo);

	UIDNavigationSystem* NavigationSystem = Cast<UIDNavigationSystem>(Architect->GetWorld()->GetNavigationSystem());

	check(NavigationSystem);

	if (SquareInfo.bFinale)
	{
		if (SquareMapInfo.CurrentSafezoneCoords == InCoords)
		{
			GenerateSafeZone(SquareInfo.AreaSquareActor, false);
		}
		else if (SquareMapInfo.NextSafezoneCoords == InCoords)
		{
			FIntPoint FinaleSquareCoords = InCoords;

			++FinaleSquareCoords.X;

			GenerateSquareFinale(InAreaTypeData, FinaleSquareCoords, RESOLVE_RIGHT, 2);
		}
	}
	else
	{
		if (SquareMapInfo.CurrentSafezoneCoords == InCoords || SquareMapInfo.NextSafezoneCoords == InCoords)
		{
			GenerateSafeZone(SquareInfo.AreaSquareActor, SquareMapInfo.NextSafezoneCoords == InCoords);
		}
	}
	NavigationSystem->UpdateNavigationBoundsForSquare(SquareInfo.AreaSquareActor, FNavigationBoundsUpdateRequest::Added);

	if (SquareInfo.NextResolveDirection != INDEX_NONE)
	{
		FIntPoint NextSquareCoords = InCoords;

		switch (SquareInfo.NextResolveDirection)
		{
			case RESOLVE_TOP:
			{
				++NextSquareCoords.Y;

				break;
			}
			case RESOLVE_RIGHT:
			{
				++NextSquareCoords.X;

				break;
			}
			case RESOLVE_BOTTOM:
			{
				--NextSquareCoords.Y;

				break;
			}
			case RESOLVE_LEFT:
			{
				--NextSquareCoords.X;

				break;
			}
		}
		UArchitectFunctionLibrary::GenerateSquareRecursive(InAreaTypeData, NextSquareCoords, SquareInfo.NextResolveDirection);
	}
}

void UArchitectFunctionLibrary::GenerateSafeZone(AAreaSquareBase* InAreaSquareActor, const bool bNextSafeZone)
{
	check(InAreaSquareActor->SquareInfo.SafeZoneActorData.SafeZoneClass);

	ASafeZoneActor*& SafeZoneActor = bNextSafeZone ? Architect->NextSafeZoneActor : Architect->CurrentSafeZoneActor;

	check(SafeZoneActor == nullptr);

	SafeZoneActor = Architect->GetWorld()->SpawnActor<ASafeZoneActor>(InAreaSquareActor->SquareInfo.SafeZoneActorData.SafeZoneClass);

	SafeZoneActor->AttachToActor(InAreaSquareActor, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true));

	FTransform OffsetTransform = InAreaSquareActor->GetBestSafeZoneTransform();

	SafeZoneActor->AddActorWorldOffset(OffsetTransform.GetLocation());

	SafeZoneActor->AddActorWorldRotation(OffsetTransform.GetRotation());

	SafeZoneActor->Initialize(bNextSafeZone);
}

void UArchitectFunctionLibrary::GenerateSquareFinale(const FAreaTypeData* InAreaTypeData, const FIntPoint& InCoords, const int32 InResolveDirection, int32 InDecrementCounter)
{
	FSquareMapInfo& SquareMapInfo = Architect->SquareMapInfo;

	TArray<FSquareInfo>& SquareInfoArray = Architect->SquareInfoArray;

	const int32 SquareIndex = InCoords.X * SquareMapInfo.Size.Y + InCoords.Y;

	FSquareInfo& SquareInfo = SquareInfoArray[SquareIndex];

	SquareInfo.PreviousResolveDirection = InResolveDirection;

	if (SquareInfo.PreviousResolveDirection == RESOLVE_RIGHT)
	{
		TArray<int32> PossibleResolveDirections = {RESOLVE_TOP, /*RESOLVE_RIGHT, */RESOLVE_BOTTOM};

		if (InCoords.Y == 0)
		{
			PossibleResolveDirections.Remove(RESOLVE_BOTTOM);
		}
		if (InCoords.Y == SquareMapInfo.Size.Y - 1)
		{
			PossibleResolveDirections.Remove(RESOLVE_TOP);
		}
		SquareInfo.NextResolveDirection = PossibleResolveDirections[GenerationStream.RandRange(0, PossibleResolveDirections.Num() - 1)];
	}
	else
	{
		SquareInfo.NextResolveDirection = INDEX_NONE;
	}
	SquareInfo.Seed = GenerationStream.GetUnsignedInt();

	check(InAreaTypeData->AreaSquareFinaleClass);

	SquareInfo.AreaSquareActor = Architect->GetWorld()->SpawnActor<AAreaSquareBase>(InAreaTypeData->AreaSquareFinaleClass);

	FVector SquareOffset = {InCoords.X * SquareInfo.AreaSquareActor->GetSquareSize(), InCoords.Y * SquareInfo.AreaSquareActor->GetSquareSize(), 0};

	SquareInfo.AreaSquareActor->AddActorWorldOffset(SquareOffset);

	SquareInfo.AreaSquareActor->Initialize(SquareInfo);

	UIDNavigationSystem* NavigationSystem = FNavigationSystem::GetCurrent<UIDNavigationSystem>(Architect->GetWorld());

	check(NavigationSystem);

	NavigationSystem->UpdateNavigationBoundsForSquare(SquareInfo.AreaSquareActor, FNavigationBoundsUpdateRequest::Added);

	if (SquareInfo.NextResolveDirection != INDEX_NONE && --InDecrementCounter > 0)
	{
		FIntPoint NextSquareCoords = InCoords;

		switch (SquareInfo.NextResolveDirection)
		{
			case RESOLVE_TOP:
			{
				++NextSquareCoords.Y;

				break;
			}
			case RESOLVE_RIGHT:
			{
				++NextSquareCoords.X;

				break;
			}
			case RESOLVE_BOTTOM:
			{
				--NextSquareCoords.Y;

				break;
			}
			default:
			{
				checkNoEntry();

				break;
			}
		}
		UArchitectFunctionLibrary::GenerateSquareFinale(InAreaTypeData, NextSquareCoords, SquareInfo.NextResolveDirection, InDecrementCounter);
	}
}

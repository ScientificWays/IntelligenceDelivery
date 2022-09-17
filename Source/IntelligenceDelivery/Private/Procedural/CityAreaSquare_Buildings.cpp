// Scientific Ways

#include "Procedural/CityAreaSquare.h"

void ACityAreaSquare::CreateBuildings()
{
	const float TileSize = SquareSize / TileFraction;

	const FCityRoadInfo& RoadInfo = SquareInfoCity.RoadInfo;

	check(RoadInfo.TopSideCoord != INDEX_NONE);
	check(RoadInfo.RightSideCoord != INDEX_NONE);
	check(RoadInfo.BottomSideCoord != INDEX_NONE);
	check(RoadInfo.LeftSideCoord != INDEX_NONE);

	const FIntPoint BottomLeftSize = {RoadInfo.BottomSideCoord, RoadInfo.LeftSideCoord};

	const FIntPoint BottomRightSize = {TileFraction - RoadInfo.BottomSideCoord - 1, RoadInfo.RightSideCoord};

	const FIntPoint TopLeftSize = {RoadInfo.TopSideCoord, TileFraction - RoadInfo.LeftSideCoord - 1};

	const FIntPoint TopRightSize = {TileFraction - RoadInfo.TopSideCoord - 1, TileFraction - RoadInfo.RightSideCoord - 1};

	const bool bBottomLeftHorizontal = BottomLeftSize.X > BottomLeftSize.Y;

	const bool bBottomRightHorizontal = BottomRightSize.X > BottomRightSize.Y;

	const bool bTopLeftHorizontal = TopLeftSize.X > TopLeftSize.Y;

	const bool bTopRightHorizontal = TopRightSize.X > TopRightSize.Y;

	if (bBottomLeftHorizontal && BottomLeftSize.X > 1 && BottomLeftSize.Y > 0)
	{
		const int32 BuildingCount = BottomLeftSize.X / 2;

		const int32 MaxBuildingLength = BottomLeftSize.Y;

		const int32 ExtraOffset = BottomLeftSize.X % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, x = ExtraOffset; i < BuildingCount; ++i, x += 2)
		{
			if (MASK_HasAny(TileMaskArray[x * TileFraction + RoadInfo.LeftSideCoord - 1], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(x + 1) * TileFraction + RoadInfo.LeftSideCoord - 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = FRotator::ZeroRotator;

			FVector BuildingOffset = {x * TileSize, RoadInfo.LeftSideCoord * TileSize, 0.0f};

			FVector BuildingScale = {1.0f, -1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({x, RoadInfo.LeftSideCoord - SampleBuildingPlan->Length}, {x + 1, RoadInfo.LeftSideCoord - 1}, MASK_Building);
		}
	}
	else if (BottomLeftSize.X > 0 && BottomLeftSize.Y > 1)
	{
		const int32 BuildingCount = BottomLeftSize.Y / 2;

		const int32 MaxBuildingLength = BottomLeftSize.X;

		const int32 ExtraOffset = BottomLeftSize.Y % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, y = ExtraOffset; i < BuildingCount; ++i, y += 2)
		{
			if (MASK_HasAny(TileMaskArray[(RoadInfo.BottomSideCoord - 1) * TileFraction + y], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(RoadInfo.BottomSideCoord - 1) * TileFraction + y + 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = {0.0f, 90.0f, 0.0f};

			FVector BuildingOffset = {RoadInfo.BottomSideCoord * TileSize, y * TileSize, 0.0f};

			FVector BuildingScale = {1.0f, 1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({RoadInfo.BottomSideCoord - SampleBuildingPlan->Length, y}, {RoadInfo.BottomSideCoord - 1, y + 1}, MASK_Building);
		}
	}
	if (bBottomRightHorizontal && BottomRightSize.X > 1 && BottomRightSize.Y > 0)
	{
		const int32 BuildingCount = BottomRightSize.X / 2;

		const int32 MaxBuildingLength = BottomRightSize.Y;

		const int32 ExtraOffset = BottomRightSize.X % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, x = RoadInfo.BottomSideCoord + 1 + ExtraOffset; i < BuildingCount; ++i, x += 2)
		{
			if (MASK_HasAny(TileMaskArray[x * TileFraction + RoadInfo.RightSideCoord - 1], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(x + 1) * TileFraction + RoadInfo.RightSideCoord - 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = FRotator::ZeroRotator;

			FVector BuildingOffset = {x * TileSize, RoadInfo.RightSideCoord * TileSize, 0.0f};

			FVector BuildingScale = {1.0f, -1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({x, RoadInfo.RightSideCoord - SampleBuildingPlan->Length}, {x + 1, RoadInfo.RightSideCoord - 1}, MASK_Building);
		}
	}
	else if (BottomRightSize.X > 0 && BottomRightSize.Y > 1)
	{
		const int32 BuildingCount = BottomRightSize.Y / 2;

		const int32 MaxBuildingLength = BottomRightSize.X;

		const int32 ExtraOffset = BottomRightSize.Y % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, y = ExtraOffset; i < BuildingCount; ++i, y += 2)
		{
			if (MASK_HasAny(TileMaskArray[(RoadInfo.BottomSideCoord + 1) * TileFraction + y], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(RoadInfo.BottomSideCoord + 1) * TileFraction + y + 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = {0.0f, -90.0f, 0.0f};

			FVector BuildingOffset = {(RoadInfo.BottomSideCoord + 1) * TileSize, y * TileSize, 0.0f};

			FVector BuildingScale = {-1.0f, 1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({RoadInfo.BottomSideCoord + 1, y}, {RoadInfo.BottomSideCoord + SampleBuildingPlan->Length, y + 1}, MASK_Building);
		}
	}
	if (bTopLeftHorizontal && TopLeftSize.X > 1 && TopLeftSize.Y > 0)
	{
		const int32 BuildingCount = TopLeftSize.X / 2;

		const int32 MaxBuildingLength = TopLeftSize.Y;

		const int32 ExtraOffset = TopLeftSize.X % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, x = ExtraOffset; i < BuildingCount; ++i, x += 2)
		{
			if (MASK_HasAny(TileMaskArray[x * TileFraction + RoadInfo.LeftSideCoord + 1], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(x + 1) * TileFraction + RoadInfo.LeftSideCoord + 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = FRotator::ZeroRotator;

			FVector BuildingOffset = {x * TileSize, (RoadInfo.LeftSideCoord + 1) * TileSize, 0.0f};

			FVector BuildingScale = {1.0f, 1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({x, RoadInfo.LeftSideCoord + 1}, {x + 1, RoadInfo.LeftSideCoord + SampleBuildingPlan->Length}, MASK_Building);
		}
	}
	else if (TopLeftSize.X > 0 && TopLeftSize.Y > 1)
	{
		const int32 BuildingCount = TopLeftSize.Y / 2;

		const int32 MaxBuildingLength = TopLeftSize.X;

		const int32 ExtraOffset = TopLeftSize.Y % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, y = RoadInfo.LeftSideCoord + 1 + ExtraOffset; i < BuildingCount; ++i, y += 2)
		{
			if (MASK_HasAny(TileMaskArray[(RoadInfo.TopSideCoord - 1) * TileFraction + y], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(RoadInfo.TopSideCoord - 1) * TileFraction + y + 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = {0.0f, 90.0f, 0.0f};

			FVector BuildingOffset = {RoadInfo.TopSideCoord * TileSize, y * TileSize, 0.0f};

			FVector BuildingScale = {1.0f, 1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({RoadInfo.TopSideCoord - SampleBuildingPlan->Length, y}, {RoadInfo.TopSideCoord - 1, y + 1}, MASK_Building);
		}
	}
	if (bTopRightHorizontal && TopRightSize.X > 1 && TopRightSize.Y > 0)
	{
		const int32 BuildingCount = TopRightSize.X / 2;

		const int32 MaxBuildingLength = TopRightSize.Y;

		const int32 ExtraOffset = TopRightSize.X % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, x = RoadInfo.TopSideCoord + 1 + ExtraOffset; i < BuildingCount; ++i, x += 2)
		{
			if (MASK_HasAny(TileMaskArray[x * TileFraction + RoadInfo.RightSideCoord + 1], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(x + 1) * TileFraction + RoadInfo.RightSideCoord + 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = FRotator::ZeroRotator;

			FVector BuildingOffset = {x * TileSize, (RoadInfo.RightSideCoord + 1) * TileSize, 0.0f};

			FVector BuildingScale = {1.0f, 1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({x, RoadInfo.RightSideCoord + 1}, {x + 1, RoadInfo.RightSideCoord + SampleBuildingPlan->Length}, MASK_Building);
		}
	}
	else if (TopRightSize.X > 0 && TopRightSize.Y > 1)
	{
		const int32 BuildingCount = TopRightSize.Y / 2;

		const int32 MaxBuildingLength = TopRightSize.X;

		const int32 ExtraOffset = TopRightSize.Y % 2 == 1 ? GenerationStream.RandRange(0, 1) : 0;

		TArray<FCityBuildingPlan*> PossibleBuildingPlanArray;

		for (FCityBuildingPlan* BuildingPlan : BuildingPlanArray)
		{
			if (BuildingPlan->Length <= MaxBuildingLength)
			{
				PossibleBuildingPlanArray.Add(BuildingPlan);
			}
		}
		check(PossibleBuildingPlanArray.Num());

		for (int32 i = 0, y = RoadInfo.RightSideCoord + 1 + ExtraOffset; i < BuildingCount; ++i, y += 2)
		{
			if (MASK_HasAny(TileMaskArray[(RoadInfo.TopSideCoord + 1) * TileFraction + y], MASK_Road)
				|| MASK_HasAny(TileMaskArray[(RoadInfo.TopSideCoord + 1) * TileFraction + y + 1], MASK_Road))
			{
				continue;
			}
			FCityBuildingPlan* SampleBuildingPlan = TArray_RandomStream(GenerationStream, PossibleBuildingPlanArray);

			const FString& SampleType = TArray_RandomStream(GenerationStream, SampleBuildingPlan->TypeVariantArray);

			FRotator BuildingRotation = {0.0f, -90.0f, 0.0f};

			FVector BuildingOffset = {(RoadInfo.TopSideCoord + 1) * TileSize, y * TileSize, 0.0f};

			FVector BuildingScale = {-1.0f, 1.0f, 1.0f};

			CreateBuilding(SampleType, BuildingRotation, BuildingOffset, BuildingScale);

			MarkArea({RoadInfo.TopSideCoord + 1, y}, {RoadInfo.TopSideCoord + SampleBuildingPlan->Length, y + 1}, MASK_Building);
		}
	}
}

void ACityAreaSquare::CreateBuilding(const FString& InSampleType, FRotator InRotation, FVector InOffset, FVector InScale)
{
	DetailActorArray.Add(SpawnActorFromDataTable(FName(InSampleType + "_Base"), {InRotation, InOffset, InScale}));

	InOffset.Z += CITY_BUILDING_BASE_HEIGHT;

	int32 FloorCount = GenerationStream.RandRange(CITY_BUILDING_FLOOR_MIN, CITY_BUILDING_FLOOR_MAX);

	check(FloorCount > 0);

	DetailActorArray.Add(SpawnActorFromDataTable(FName(InSampleType + "_FloorFirst"), {InRotation, InOffset, InScale}));

	InOffset.Z += CITY_BUILDING_FLOOR_HEIGHT;

	for (int32 i = 1; i < FloorCount; ++i)
	{
		DetailActorArray.Add(SpawnActorFromDataTable(FName(InSampleType + "_Floor"), {InRotation, InOffset, InScale}));

		InOffset.Z += CITY_BUILDING_FLOOR_HEIGHT;
	}
	DetailActorArray.Add(SpawnActorFromDataTable(FName(InSampleType + "_Roof"), {InRotation, InOffset, InScale}));
}

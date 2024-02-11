// Scientific Ways

#include "Mapping/PathNode.h"

APathNode::APathNode(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	PathPercentage = 0.0f;

#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_PathNode.T_PathNode'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Editor
#if WITH_EDITOR
void APathNode::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(APathNode, PathPercentage))
		{
			
		}
	}
}

void APathNode::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (APathNode* OldPathNode = Cast<APathNode>(InOldActor))
	{
		PathPercentage = OldPathNode->PathPercentage;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void APathNode::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();


}
//~ End Initialize

//~ Begin Utilities
float APathNode::GetPathNodeWeightedPercentage(const TArray<APathNode*>& InSortedPathNodeArray, const FVector& InCheckLocation)
{
	if (InSortedPathNodeArray.IsEmpty())
	{
		return -1.0f;
	}
	TArray<float> SortedPathNodeDistanceSquaredArray;
	int32 NearestPathNodeIndex = INDEX_NONE;
	float NearestPathNodeDistanceSquared = FLT_MAX;

	for (int32 SampleIndex = 0; SampleIndex < InSortedPathNodeArray.Num(); ++SampleIndex)
	{
		APathNode* SamplePathNode = InSortedPathNodeArray[SampleIndex];
		float SampleDistanceSquared = (SamplePathNode->GetActorLocation() - InCheckLocation).SizeSquared();

		if (SampleDistanceSquared < NearestPathNodeDistanceSquared)
		{
			NearestPathNodeIndex = SampleIndex;
			NearestPathNodeDistanceSquared = SampleDistanceSquared;
		}
		SortedPathNodeDistanceSquaredArray.Add(SampleDistanceSquared);
	}
	check(InSortedPathNodeArray.IsValidIndex(NearestPathNodeIndex));

	int32 SecondNearestPathNodeIndex = INDEX_NONE;
	float SecondNearestPathNodeDistanceSquared = FLT_MAX;
	int32 PreviousPathNodeIndex = NearestPathNodeIndex - 1;

	if (InSortedPathNodeArray.IsValidIndex(PreviousPathNodeIndex))
	{
		if (SortedPathNodeDistanceSquaredArray[PreviousPathNodeIndex] < SecondNearestPathNodeDistanceSquared)
		{
			SecondNearestPathNodeIndex = PreviousPathNodeIndex;
			SecondNearestPathNodeDistanceSquared = SortedPathNodeDistanceSquaredArray[PreviousPathNodeIndex];
		}
	}
	int32 NextPathNodeIndex = NearestPathNodeIndex + 1;

	if (InSortedPathNodeArray.IsValidIndex(NextPathNodeIndex))
	{
		if (SortedPathNodeDistanceSquaredArray[NextPathNodeIndex] < SecondNearestPathNodeDistanceSquared)
		{
			SecondNearestPathNodeIndex = NextPathNodeIndex;
			SecondNearestPathNodeDistanceSquared = SortedPathNodeDistanceSquaredArray[NextPathNodeIndex];
		}
	}
	if (SecondNearestPathNodeIndex == INDEX_NONE)
	{
		return InSortedPathNodeArray[NearestPathNodeIndex]->BP_GetPercentageMin_Implementation();
	}
	float NearestPathNodeDistanceSquaredSum = NearestPathNodeDistanceSquared + SecondNearestPathNodeDistanceSquared;
	float NearestPathNodeWeight = (1.0f - NearestPathNodeDistanceSquared / NearestPathNodeDistanceSquaredSum);

	float SecondNearestPathNodeWeight = (1.0f - SecondNearestPathNodeDistanceSquared / NearestPathNodeDistanceSquaredSum);
	float OutWeightedPercentage = NearestPathNodeWeight * InSortedPathNodeArray[NearestPathNodeIndex]->BP_GetPercentageMin_Implementation() + SecondNearestPathNodeWeight * InSortedPathNodeArray[SecondNearestPathNodeIndex]->BP_GetPercentageMin_Implementation();

	/*float OutWeightedPercentage = 0.0f;
	float TotalDistanceSquared = 0.0f;

	int32 RangeStart = FMath::Max(NearestPathNodeIndex - 1, 0);
	int32 RangeEnd = FMath::Min(NearestPathNodeIndex + 1, InSortedPathNodeArray.Num() - 1);

	for (int32 SampleIndex = RangeStart; SampleIndex <= RangeEnd; ++SampleIndex)
	{
		float SampleDistanceSquared = SortedPathNodeDistanceSquaredArray[SampleIndex];
		TotalDistanceSquared += SampleDistanceSquared;
	}
	check(RangeEnd - RangeStart > 0);

	float ExtraScale = 1.0f / (float)(RangeEnd - RangeStart);

	for (int32 SampleIndex = RangeStart; SampleIndex <= RangeEnd; ++SampleIndex)
	{
		APathNode* SamplePathNode = InSortedPathNodeArray[SampleIndex];
		float SampleDistanceSquared = SortedPathNodeDistanceSquaredArray[SampleIndex];
		OutWeightedPercentage += (1.0f - SampleDistanceSquared / TotalDistanceSquared) * ExtraScale * SamplePathNode->BP_GetPercentageMin_Implementation();
	}*/
	return OutWeightedPercentage;
}
//~ End Utilities

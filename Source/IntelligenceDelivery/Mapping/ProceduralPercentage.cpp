// Scientific Ways

#include "Mapping/ProceduralPercentage.h"

#include "Mapping/PathNode.h"

#include "Interfaces/PercentageInterface.h"

AProceduralPercentage::AProceduralPercentage(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	ReferencePathNodeTag = NAME_None;
	bSearchOnlyInCurrentLevel = false;

#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_ProceduralPercentage.T_ProceduralPercentage'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Initialize
void AProceduralPercentage::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}
//~ End Initialize

//~ Begin Common
#if WITH_EDITOR
void AProceduralPercentage::UpdatePercentage()
{
	if (SettingsArray.IsEmpty())
	{
		return;
	}
	TArray<APathNode*> PathNodeArray;

	for (TActorIterator<APathNode> SamplePathNode(GetWorld()); SamplePathNode; ++SamplePathNode)
	{
		if (!SamplePathNode->IsEnabled())
		{
			continue;
		}
		if (!SamplePathNode->ActorHasTag(ReferencePathNodeTag))
		{
			continue;
		}
		PathNodeArray.Add(*SamplePathNode);
	}
	if (PathNodeArray.IsEmpty())
	{
		return;
	}
	PathNodeArray.Sort([](const APathNode& InFirst, const APathNode& InSecond)
	{
		return InFirst.BP_GetPercentageMin_Implementation() < InSecond.BP_GetPercentageMin_Implementation();
	});
	for (const FPercentageGenerationSettings& Settings : SettingsArray)
	{
		const float RoundMul = FMath::Pow(10.0f, (float)Settings.RoundDigits);

		for (TActorIterator<AActor> SampleActor(GetWorld(), Settings.TargetClass); SampleActor; ++SampleActor)
		{
			if (bSearchOnlyInCurrentLevel && SampleActor->GetLevel() != GetLevel())
			{
				continue;
			}
			if (!Settings.OptionalFilterTag.IsNone() && !SampleActor->ActorHasTag(Settings.OptionalFilterTag))
			{
				continue;
			}
			if (SampleActor->Implements<UPercentageInterface>()
				&& !IPercentageInterface::Execute_BP_SkipForProcedural(*SampleActor)
				&& SampleActor->Modify())
			{
				float BasePercentage = APathNode::GetPathNodeWeightedPercentage(PathNodeArray, SampleActor->GetActorLocation());
				BasePercentage += Settings.Offset;

				float PercentageMin = BasePercentage;
				float PercentageMax = BasePercentage + Settings.Span;

				IPercentageInterface::Execute_BP_SetPercentageMin(*SampleActor, FMath::Clamp(FMath::RoundToFloat(PercentageMin * RoundMul) / RoundMul, 0.0f, 100.0f));
				IPercentageInterface::Execute_BP_SetPercentageMax(*SampleActor, FMath::Clamp(FMath::RoundToFloat(PercentageMax * RoundMul) / RoundMul, 0.0f, 100.0f));
			}
		}
	}
}
#endif // WITH_EDITOR
//~ End Common

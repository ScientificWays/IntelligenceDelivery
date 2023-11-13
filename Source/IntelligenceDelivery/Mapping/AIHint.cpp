// Scientific Ways

#include "Mapping/AIHint.h"

#include "AI/IDAIController.h"

#include "Framework/Analyst.h"

AAIHint::AAIHint()
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_AIHint.T_AIHint'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA

	bNetLoadOnClient = false;
}

//~ Begin Initialize
void AAIHint::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (AAnalyst* Analyst = AAnalyst::GetAnalyst(this))
	{
		Analyst->RegisterAIHint(this);
	}
}

void AAIHint::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	TArray<AIDAIController*> OccupiedByArrayCopy = OccupiedByArray;

	for (AIDAIController* SampleOccupant : OccupiedByArrayCopy)
	{
		check(SampleOccupant->GetOccupiedAIHint() == this);
		SampleOccupant->TryUnOccupyCurrentAIHint();
	}
	if (AAnalyst* Analyst = AAnalyst::GetAnalyst(this))
	{
		Analyst->UnRegisterAIHint(this);
	}
	Super::EndPlay(InReason);
}
//~ End Initialize

//~ Begin Properties
void AAIHint::SetHintTag(const FName& InTag, const bool bUpdateAnalystData)
{
	if (bUpdateAnalystData)
	{
		if (AAnalyst* Analyst = AAnalyst::GetAnalyst(this))
		{
			Analyst->UnRegisterAIHint(this);
			HintTag = InTag;
			Analyst->RegisterAIHint(this);
		}
	}
}

bool AAIHint::K2_IsValidHintFor_Implementation(const AIDAIController* InQuerier) const
{
	return true;
}

void AAIHint::HandleOccupied(AIDAIController* ByController)
{
	check(!OccupiedByArray.Contains(ByController));
	OccupiedByArray.Add(ByController);
	K2_OnOccupied(ByController);
}

void AAIHint::HandleUnOccupied(AIDAIController* ByController)
{
	check(OccupiedByArray.Contains(ByController));
	OccupiedByArray.Remove(ByController);
	K2_OnUnOccupied(ByController);
}
//~ End Properties

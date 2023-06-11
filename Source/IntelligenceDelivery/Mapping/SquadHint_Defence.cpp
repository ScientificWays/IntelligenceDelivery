// Scientific Ways

#include "Mapping/SquadHint_Defence.h"

ASquadHint_Defence::ASquadHint_Defence()
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet())
	{
		if (BillboardComponent)
		{
			static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_SquadHint_Defence.T_SquadHint_Defence'"));
			BillboardComponent->SetSprite(BillboardTextureObject.Get());
			BillboardComponent->SetMobility(EComponentMobility::Static);
		}
		if (ArrowComponent)
		{
			ArrowComponent->ArrowColor = FColor(255, 128, 0, 255);
		}
	}
#endif // WITH_EDITORONLY_DATA
	PercentageMin = 0.0f;
	PercentageMax = 100.0f;

	DefenceDesiredRadius = 250.0f;
	DefenceRequiredRadius = 500.0f;

	MaxDefenderPawnNum = 2;
}

//~ Begin Editor
#if WITH_EDITOR
void ASquadHint_Defence::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ASquadHint_Defence, PercentageMin))
		{
			if (PercentageMin > PercentageMax)
			{
				PercentageMax = PercentageMin;
			}
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ASquadHint_Defence, PercentageMax))
		{
			if (PercentageMax < PercentageMin)
			{
				PercentageMin = PercentageMax;
			}
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ASquadHint_Defence, DefenceDesiredRadius))
		{
			if (DefenceDesiredRadius > DefenceRequiredRadius)
			{
				DefenceRequiredRadius = DefenceDesiredRadius;
			}
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ASquadHint_Defence, DefenceRequiredRadius))
		{
			if (DefenceRequiredRadius < DefenceDesiredRadius)
			{
				DefenceDesiredRadius = DefenceRequiredRadius;
			}
		}
	}
}

void ASquadHint_Defence::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (ASquadHint_Defence* OldDefenceSquadHint = Cast<ASquadHint_Defence>(InOldActor))
	{
		PercentageMin = OldDefenceSquadHint->PercentageMin;
		PercentageMax = OldDefenceSquadHint->PercentageMax;
		DefenceDesiredRadius = OldDefenceSquadHint->DefenceDesiredRadius;
		DefenceRequiredRadius = OldDefenceSquadHint->DefenceRequiredRadius;
		MaxDefenderPawnNum = OldDefenceSquadHint->MaxDefenderPawnNum;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void ASquadHint_Defence::PostInitializeComponents()
{
	Super::PostInitializeComponents();


}
//~ End Initialize

//~ Begin Tick
void ASquadHint_Defence::Tick(float InDeltaTime)
{
	Super::Tick(InDeltaTime);

	//AddCurrentPercentage(-0.3f);


}
//~ End Tick

//~ Start State
//void ASquadHint_Defence::AddCurrentPercentage(float InValue) 
//{
//	CurrentPercentage += InValue;  
//	
//	CurrentPercentage = FMath::Clamp(CurrentPercentage, 0.f, 100.f);
//}
//~ End State

//~ Begin Defenders
bool ASquadHint_Defence::IsNeedDefenderPawns()
{
	return DefenderPawnArray.Num() < MaxDefenderPawnNum;
}

bool ASquadHint_Defence::TryAddDefenderPawn(APawn* InPawn)
{
	if (IsNeedDefenderPawns())
	{
		DefenderPawnArray.AddUnique(InPawn);

		return true;
	}
	return false;
}

void ASquadHint_Defence::RemoveDefenderPawn(APawn* InPawn)
{
	DefenderPawnArray.RemoveSwap(InPawn);
}

void ASquadHint_Defence::ClearDefenderPawnsIfNeed(float InDeltaTime)
{
	if (DefendersClearTimeLeft < InDeltaTime)
	{
		DefendersClearTimeLeft = DefendersClearTimer;

		for (int32 i = 0; i < DefenderPawnArray.Num(); i++)
		{
			if (DefenderPawnArray[i]->IsPendingKillPending())
			{
				RemoveDefenderPawn(DefenderPawnArray[i]);
			}
		}
	}
	else
	{
		DefendersClearTimeLeft -= InDeltaTime;
	}
}
//~ End Defenders

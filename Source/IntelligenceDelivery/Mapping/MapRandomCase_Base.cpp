// Scientific Ways

#include "Mapping/MapRandomCase_Base.h"

#include "Framework/IDGameMode.h"
#include "Framework/FrameworkFunctionLibrary.h"

AMapRandomCase_Base::AMapRandomCase_Base(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_MapRandomCase.T_MapRandomCase'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Editor
#if WITH_EDITOR
void AMapRandomCase_Base::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		
	}
}

void AMapRandomCase_Base::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (AMapRandomCase_Base* OldBaseMapRandomCase = Cast<AMapRandomCase_Base>(InOldActor))
	{
		bTriggerOnBeginPlay = OldBaseMapRandomCase->bTriggerOnBeginPlay;
		bUseSessionSeed = OldBaseMapRandomCase->bUseSessionSeed;
		BaseSeed = OldBaseMapRandomCase->BaseSeed;
		bForceRandomSeed = OldBaseMapRandomCase->bForceRandomSeed;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AMapRandomCase_Base::BeginPlay()
{
	Super::BeginPlay();

	if (bTriggerOnBeginPlay)
	{
		TriggerRandom();
	}
}
//~ End Initialize

//~ Begin Cases
const FName& AMapRandomCase_Base::TriggerRandom()
{
	TArray<FName> KeyArray;
	GetKeyArray(KeyArray);

	TArray<float> WeightArray;
	GetWeightArray(WeightArray);

	if (KeyArray.IsEmpty() || KeyArray.Num() != WeightArray.Num())
	{
		return FDefaultContainers::EmptyName;
	}
	FRandomStream RandomStream;

	if (bForceRandomSeed)
	{
		RandomStream.GenerateNewSeed();
	}
	else
	{
		int32 FinalSeed = BaseSeed;

		if (bUseSessionSeed)
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
			check(IDGameMode);
			FinalSeed += IDGameMode->GetSessionSeed();
		}
		RandomStream.Initialize(FinalSeed);
	}
	int32 SampleIndex = UFrameworkFunctionLibrary::GetRandomIndexFromWeightArrayFromStream(WeightArray, RandomStream);
	const FName& SampleCase = KeyArray[SampleIndex];

	OnRandomCaseTriggerDelegate.Broadcast(SampleCase);
	OnRandomCaseTrigger(SampleCase);

	return SampleCase;
}
//~ End Cases

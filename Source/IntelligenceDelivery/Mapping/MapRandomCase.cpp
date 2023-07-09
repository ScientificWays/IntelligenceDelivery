// Scientific Ways

#include "Mapping/MapRandomCase.h"

#include "Framework/IDGameMode.h"
#include "Framework/FrameworkFunctionLibrary.h"

AMapRandomCase::AMapRandomCase(const FObjectInitializer& InObjectInitializer)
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

//~ Begin Initialize
void AMapRandomCase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	
}

void AMapRandomCase::BeginPlay()
{
	Super::BeginPlay();

	if (bPickOnBeginPlay)
	{
		PickRandom();
	}
}
//~ End Initialize

//~ Begin Cases
void AMapRandomCase::PickRandom()
{
	TArray<FName> KeyArray;
	CaseWeightMap.GenerateKeyArray(KeyArray);

	TArray<float> ValueArray;
	CaseWeightMap.GenerateValueArray(ValueArray);

	FRandomStream RandomStream;
	if (bUseGameModeSeed)
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
		check(IDGameMode);

		RandomStream.Initialize(IDGameMode->K2_GetRandomCaseSeed(this));
	}
	else if (bUseOverrideSeed)
	{
		RandomStream.Initialize(OverrideSeed);
	}
	else
	{
		RandomStream.GenerateNewSeed();
	}
	int32 SampleIndex = UFrameworkFunctionLibrary::GetRandomIndexFromWeightArrayFromStream(ValueArray, RandomStream);
	OnRandomCasePickDelegate.Broadcast(KeyArray[SampleIndex]);
}
//~ End Cases

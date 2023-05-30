// Scientific Ways

#include "Mapping/MappingActor_Base.h"

AMappingActor_Base::AMappingActor_Base(const FObjectInitializer& InObjectInitializer)
{
#if WITH_EDITORONLY_DATA
	BillboardComponent = CreateOptionalDefaultSubobject<UBillboardComponent>(TEXT("BillboardComponent"));
	RootComponent = BillboardComponent;

	ArrowComponent = CreateOptionalDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));

	if (!IsRunningCommandlet())
	{
		if (BillboardComponent)
		{
			// Structure to hold one-time initialization
			struct FConstructorStatics
			{
				ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTexture;
				FName ID_Info;
				FText NAME_Info;
				FConstructorStatics()
					: BillboardTexture(TEXT("/Engine/EditorResources/S_Actor"))
					, ID_Info(TEXT("Info"))
					, NAME_Info(NSLOCTEXT("BillboardCategory", "Info", "Info")) {}
			};
			static FConstructorStatics ConstructorStatics;
			BillboardComponent->Sprite = ConstructorStatics.BillboardTexture.Get();
			BillboardComponent->SpriteInfo.Category = ConstructorStatics.ID_Info;
			BillboardComponent->SpriteInfo.DisplayName = ConstructorStatics.NAME_Info;
			BillboardComponent->bIsScreenSizeScaled = true;
			BillboardComponent->bEnableAutoLODGeneration = false;
		}
		if (ArrowComponent)
		{
			ArrowComponent->bTreatAsASprite = true;
			ArrowComponent->ArrowSize = 1.0f;
			ArrowComponent->ArrowColor = FColor(255, 255, 255, 255);
			ArrowComponent->SetUsingAbsoluteScale(true);
			ArrowComponent->bIsScreenSizeScaled = true;
			ArrowComponent->SetupAttachment(RootComponent);
		}
	}
	bEnableAutoLODGeneration = false;
	bIsSpatiallyLoaded = false;
#endif // WITH_EDITORONLY_DATA
	PrimaryActorTick.bCanEverTick = false;

	bNetLoadOnClient = false;
	bReplicates = false;
	SetReplicatingMovement(false);
	//NetUpdateFrequency = 1.0f;

	SetHidden(true);
	SetCanBeDamaged(false);

	bEnabled = true;
}

//~ Begin Initialize
void AMappingActor_Base::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	
}
//~ End Initialize

//~ Begin Common
void AMappingActor_Base::SetEnabled(const bool bNewEnabled)
{
	if (bNewEnabled != bEnabled)
	{
		bEnabled = bNewEnabled;

		if (bEnabled)
		{
			OnEnabledDelegate.Broadcast();
		}
		else
		{
			OnDisabledDelegate.Broadcast();
		}
	}
}
//~ End Common

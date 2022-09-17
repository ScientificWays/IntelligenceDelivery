// Scientific Ways

#include "Mapping/MapMeshStatic.h"

AMapMeshStatic::AMapMeshStatic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));

	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);

	StaticMeshComponent->Mobility = EComponentMobility::Movable;

	StaticMeshComponent->bUseDefaultCollision = true;

	SetHidden(false);

	SetCanBeDamaged(true);

	bEnableAutoLODGeneration = true;

	RootComponent = StaticMeshComponent;
}

void AMapMeshStatic::BeginPlay()
{
	Super::BeginPlay();

	
}

void AMapMeshStatic::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UpdateMaterial();
}

#if WITH_EDITOR
void AMapMeshStatic::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AMapMeshStatic, MaterialIndex) || PropertyName == GET_MEMBER_NAME_CHECKED(AMapMeshStatic, MaterialArray))
		{
			UpdateMaterial();
		}
	}
}
#endif // WITH_EDITOR

void AMapMeshStatic::UpdateMaterial()
{
	StaticMeshComponent->SetMaterial(0, MaterialArray[MaterialIndex]);
}

void AMapMeshStatic::OnSetMaterialIndex(const FString& InInputValue)
{
	MaterialIndex = FCString::Atoi(*InInputValue);

	UpdateMaterial();
}

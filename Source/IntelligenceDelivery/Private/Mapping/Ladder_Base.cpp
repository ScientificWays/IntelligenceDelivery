// Scientific Ways

#include "Mapping/Ladder_Base.h"

// Sets default values
ALadder_Base::ALadder_Base()
{
	PrimaryActorTick.bCanEverTick = true;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootSceneComponent");

	SetRootComponent(RootSceneComponent);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("StaticMeshComponent");

	StaticMeshComponent->SetupAttachment(RootComponent);

	BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");

	BoxComponent->SetupAttachment(RootComponent);

	ArrowComponent = CreateDefaultSubobject<UArrowComponent>("ArrowComponent");

	ArrowComponent->SetupAttachment(RootComponent);
}

void ALadder_Base::BeginPlay()
{
	Super::BeginPlay();
	
}

void ALadder_Base::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


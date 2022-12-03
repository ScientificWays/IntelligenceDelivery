// Scientific Ways

#include "Mapping/LadderActor.h"

// Sets default values
ALadderActor::ALadderActor()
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

void ALadderActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void ALadderActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


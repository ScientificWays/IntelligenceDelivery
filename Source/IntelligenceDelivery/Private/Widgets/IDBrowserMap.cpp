// Scientific Ways

#include "Widgets/IDBrowserMap.h"

AIDBrowserMap::AIDBrowserMap()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	MapMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MapMeshComponent"));

	MapMeshComponent->SetupAttachment(RootComponent);

	SceneCaptureComponent = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComponent"));

	SceneCaptureComponent->SetupAttachment(RootComponent);

	SceneCaptureComponent->ShowOnlyActorComponents(this);
}

//~ Begin Editor
#if WITH_EDITOR
void AIDBrowserMap::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDBrowserMap, CurrentCoordinates))
		{

		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AIDBrowserMap::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}

void AIDBrowserMap::BeginPlay()
{
	Super::BeginPlay();

	if (!IsNetMode(ENetMode::NM_DedicatedServer))
	{
		LocalPlayerController = UGameplayStatics::GetPlayerController(this, 0);

		check(LocalPlayerController);

		UpdateCoordinates();

		UpdateScale();
	}
}
//~ End Initialize

//~ Begin Update
void AIDBrowserMap::ApplyMouseMove(const FVector2D& InValue, const bool bAsDelta)
{
	CurrentCoordinates = bAsDelta ? CurrentCoordinates + InValue * CurrentScale : InValue;

	UpdateCoordinates();
}

void AIDBrowserMap::ApplyScale(float InValue, const bool bAsDelta)
{
	CurrentScale = bAsDelta ? CurrentScale + InValue * -0.1f * CurrentScale : InValue;

	UpdateScale();

	UpdateCoordinates();
}

void AIDBrowserMap::UpdateCoordinates()
{
	CurrentCoordinates.X = FMath::Clamp(CurrentCoordinates.X, -1.0f + CurrentScale * 0.5f, 1.0f - CurrentScale * 0.5f);

	CurrentCoordinates.Y = FMath::Clamp(CurrentCoordinates.Y, -1.0f + CurrentScale * 0.5f, 1.0f - CurrentScale * 0.5f);

	SceneCaptureComponent->SetRelativeLocation({ 0.0f, CurrentCoordinates.X * 900.0f, CurrentCoordinates.Y * 500.0f });
}

void AIDBrowserMap::UpdateScale()
{
	CurrentScale = FMath::Clamp(CurrentScale, 0.1f, 1.0f);

	SceneCaptureComponent->FOVAngle = CurrentScale * 90.0f;
}
//~ End Update

// Scientific Ways

#include "Procedural/AreaSquareBase.h"

#include "Framework/IDGameMode.h"
#include "Framework/Architect.h"

#include "AI/IDNavigationSystem.h"
//#include "Gameplay/Characters/AgentCharacter.h"

FIntPoint AAreaSquareBase::PlaceholderCoords = INDEX_NONE;

AAreaSquareBase::AAreaSquareBase()
{
	PrimaryActorTick.bCanEverTick = false;

	SetActorTickEnabled(false);

	SetCanBeDamaged(false);

	bReplicates = true;

	NetCullDistanceSquared = 40000.0f * 40000.0f;

	NetUpdateFrequency = 1.0f;

	MinNetUpdateFrequency = 0.1f;

	RootComponent = CreateDefaultSubobject<USceneComponent>("AreaRootComponent");

	SquareSize = 20000.0f;

	TileFraction = 5;

	bSquareInfoReplicated = false;

	bSquareInfoSpecialReplicated = false;

	AreaBoundsTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("AreaBoundsTrigger"));

	AreaBoundsTrigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));

	AreaBoundsTrigger->SetRelativeLocation({SquareSize / 2, SquareSize / 2, WALL_HEIGHT / 2});

	AreaBoundsTrigger->SetBoxExtent({SquareSize / 2, SquareSize / 2, WALL_HEIGHT / 2});

	AreaBoundsTrigger->SetupAttachment(RootComponent);
}

void AAreaSquareBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AAreaSquareBase, SquareInfo);
}

void AAreaSquareBase::EndPlay(const EEndPlayReason::Type InReason)
{
	UIDNavigationSystem* NavigationSystem = FNavigationSystem::GetCurrent<UIDNavigationSystem>(GetWorld());

	if (NavigationSystem)
	{
		NavigationSystem->UpdateNavigationBoundsForSquare(this, FNavigationBoundsUpdateRequest::Removed);
	}
	for (AActor* SquareDetailActor : DetailActorArray)
	{
		if (SquareDetailActor)
		{
			SquareDetailActor->Destroy();
		}
	}
	Super::EndPlay(InReason);
}

FBox AAreaSquareBase::GetSquareBounds() const
{
	FVector BoundsStart = GetActorLocation();

	FVector BoundsEnd = BoundsStart + FVector(SquareSize, SquareSize, 2000.0f);

	return FBox(BoundsStart, BoundsEnd);
}

FVector AAreaSquareBase::GetNavigableCenter() const
{
	return GetActorLocation() + FVector(SquareSize / 2, SquareSize / 2, 100.0f);
}

void AAreaSquareBase::Initialize(const FSquareInfo& InSquareInfo)
{
	check(InitializeCounter == 0);

	++InitializeCounter;

	if (ConnectionDataTable)
	{
		ConnectionDataTable->GetAllRows<FConnectionData>(FString(), ConnectionDataArray);
	}
	// Replication will be later so we can set some data later
	SquareInfo = InSquareInfo;

	GenerationStream.Initialize(SquareInfo.Seed);

	if (HasAuthority())
	{
		ServerGenerateSquareInfoSpecial();

		GenerateSafeZoneData();

		SetSafeZonePlacementDirection();

		FScriptDelegate OnAreaBoundsOverlapDelegate;

		OnAreaBoundsOverlapDelegate.BindUFunction(this, TEXT("OnAreaBoundsOverlap"));

		AreaBoundsTrigger->OnComponentBeginOverlap.Add(OnAreaBoundsOverlapDelegate);
	}
	GenerationStream.Reset();
}

void AAreaSquareBase::GenerateSafeZoneData()
{
	check(HasAuthority());

	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AArchitect* Architect = IDGameMode->GetArchitect();

	const FSquareMapInfo& SquareMapInfo = Architect->GetSquareMapInfo();

	if (SquareMapInfo.CurrentSafezoneCoords == SquareInfo.Coords)
	{
		FName SafeZoneType = Architect->GetSafeZoneType(false);

		const FSafeZoneTypeData* SafeZoneTypeData = Architect->SafeZoneTypeDataTable->FindRow<FSafeZoneTypeData>(SafeZoneType, FString());

		SquareInfo.SafeZoneActorData = SafeZoneTypeData->SafeZoneActorDataArray[GenerationStream.RandRange(0, SafeZoneTypeData->SafeZoneActorDataArray.Num() - 1)];
	}
	else if (SquareMapInfo.NextSafezoneCoords == SquareInfo.Coords)
	{
		if (SquareInfo.bFinale)
		{
			return;
		}
		FName SafeZoneType = Architect->GetSafeZoneType(true);

		const FSafeZoneTypeData* SafeZoneTypeData = Architect->SafeZoneTypeDataTable->FindRow<FSafeZoneTypeData>(SafeZoneType, FString());

		SquareInfo.SafeZoneActorData = SafeZoneTypeData->SafeZoneActorDataArray[GenerationStream.RandRange(0, SafeZoneTypeData->SafeZoneActorDataArray.Num() - 1)];
	}
}

AGeneratedDetailActor* AAreaSquareBase::SpawnActorFromDataTable(const FName& InActorType, const FTransform& InLocalTransform)
{
	const FProceduralActorTypeData* ActorData = DetailActorDataTable->FindRow<FProceduralActorTypeData>(InActorType, FString());

	check(ActorData);

	int32 ActorSampleIndex = GenerationStream.RandRange(0, ActorData->ActorVariantArray.Num() - 1);

	AGeneratedDetailActor* NewActor = GetWorld()->SpawnActor<AGeneratedDetailActor>(ActorData->ActorVariantArray[ActorSampleIndex]);

	NewActor->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true));

	NewActor->AddActorWorldOffset(InLocalTransform.GetLocation());

	NewActor->AddActorWorldRotation(InLocalTransform.GetRotation());
	
	NewActor->SetActorScale3D(InLocalTransform.GetScale3D());

	// Necessary when negating the value of actor's scale
	NewActor->MarkComponentsRenderStateDirty();

	return NewActor;
}

void AAreaSquareBase::OnAreaBoundsOverlap(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComp, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult)
{
	check(HasAuthority());

	/*if (AAgentCharacter* AgentCharacter = Cast<AAgentCharacter>(InOtherActor))
	{
		if (bAreaBoundsTriggerOverlapped)
		{
			return;
		}
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		if (SquareInfo.NextAreaSquare)
		{
			
		}
		bAreaBoundsTriggerOverlapped = true;
	}*/
}

void AAreaSquareBase::OnRep_SquareInfo()
{
	bSquareInfoReplicated = true;

	if (bSquareInfoSpecialReplicated)
	{
		if (InitializeCounter > 0)
		{
			UE_LOG(LogProcedural, Error, TEXT("%s OnRep_SquareInfo() InitializeCounter exceeds 1! Skip Initialize()"), *GetName());

			return;
		}
		Initialize(SquareInfo);
	}
}

void AAreaSquareBase::OnRep_SquareInfoSpecial()
{
	bSquareInfoSpecialReplicated = true;

	if (bSquareInfoReplicated)
	{
		if (InitializeCounter > 0)
		{
			UE_LOG(LogProcedural, Error, TEXT("%s OnRep_SquareInfoSpecial() InitializeCounter exceeds 1! Skip Initialize()"), *GetName());

			return;
		}
		Initialize(SquareInfo);
	}
}

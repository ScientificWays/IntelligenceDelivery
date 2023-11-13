// Scientific Ways

#include "Mapping/Volumes/TriggerVolume_Team.h"

#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Interfaces/TeamInterface.h"

ATriggerVolume_Team::ATriggerVolume_Team()
{
	BrushColor.R = 50;
	BrushColor.G = 130;
	BrushColor.B = 255;
	BrushColor.A = 255;

	bDestroyAfterTeamMemberBeginOverlap = false;
	bDestroyAfterTeamMemberEndOverlap = false;
}

//~ Begin Initialize
void ATriggerVolume_Team::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	
}

void ATriggerVolume_Team::BeginPlay() // AActor
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Trigger
bool ATriggerVolume_Team::CheckAllTeamMembersOverlap() const
{
	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		TArray<AIDCharacter_Base*> TargetTeamCharacterArray;
		IDGameState->GetTeamCharacterArray(TargetTeamSet, TargetTeamCharacterArray);
		
		return AIDTriggerVolume_Base::IsAllActorsOverlapVolume(this, static_cast<TArray<AActor*>>(TargetTeamCharacterArray));
	}
	return false;
}

bool ATriggerVolume_Team::CheckNoneTeamMembersOverlap() const
{
	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		TArray<AIDCharacter_Base*> TargetTeamCharacterArray;
		IDGameState->GetTeamCharacterArray(TargetTeamSet, TargetTeamCharacterArray);

		return !AIDTriggerVolume_Base::IsAnyActorOverlapsVolume(this, static_cast<TArray<AActor*>>(TargetTeamCharacterArray));
	}
	return false;
}

void ATriggerVolume_Team::NotifyActorBeginOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorBeginOverlap(InOtherActor);

	if (TScriptInterface<ITeamInterface> OtherTeamInterface = InOtherActor)
	{
		const FName& OtherTeamName = OtherTeamInterface->GetTeamName();
		if (TargetTeamSet.Contains(OtherTeamName))
		{
			OnTeamMemberBeginOverlapDelegate.Broadcast(this, OtherTeamInterface);
			if (bCheckForAllTeamMembers && CheckAllTeamMembersOverlap())
			{
				OnAllTeamMembersOverlapDelegate.Broadcast(this);
			}
			if (bDestroyAfterTeamMemberBeginOverlap)
			{
				Destroy();
			}
		}
	}
}

void ATriggerVolume_Team::NotifyActorEndOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorEndOverlap(InOtherActor);

	if (TScriptInterface<ITeamInterface> OtherTeamInterface = InOtherActor)
	{
		const FName& OtherTeamName = OtherTeamInterface->GetTeamName();
		if (TargetTeamSet.Contains(OtherTeamName))
		{
			OnTeamMemberEndOverlapDelegate.Broadcast(this, OtherTeamInterface);
			if (bCheckForAllTeamMembers && CheckNoneTeamMembersOverlap())
			{
				OnNoneTeamMembersOverlapDelegate.Broadcast(this);
			}
			if (bDestroyAfterTeamMemberEndOverlap)
			{
				Destroy();
			}
		}
	}
}
//~ End Trigger

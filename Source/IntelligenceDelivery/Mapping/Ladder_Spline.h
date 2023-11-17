// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/InteractInterface.h"

#include "Mapping/MappingActor_Base.h"

#include "NavLinkHostInterface.h"
#include "NavLinkRenderingComponent.h"

#include "Ladder_Spline.generated.h"

/**
*
*/
UCLASS()
class INTELLIGENCEDELIVERY_API ALadder_Spline : public AMappingActor_Base, public IInteractInterface, public INavLinkHostInterface
{
	GENERATED_BODY()
	
public:	

	ALadder_Spline(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
protected:
	virtual void PostRegisterAllComponents() override; // AActor
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin AI
public:
	virtual bool GetNavigationLinksClasses(TArray<TSubclassOf<UNavLinkDefinition>>& OutClasses) const override; // INavLinkHostInterface
	virtual bool GetNavigationLinksArray(TArray<FNavigationLink>& OutLinks, TArray<FNavigationSegmentLink>& OutSegments) const override; // INavLinkHostInterface
	virtual void ResumePathFollowing(AController* InController);
	void UpdateLadderMovementDirectionForAI(class AIDCharacter_Base* InControlledCharacter);
protected:
	virtual bool CustomLinkFilter(const class UIDNavLinkCustomComponent* InLinkComponent, const UObject* InQuerier) const;
	virtual void NotifyCustomLinkReached(class UNavLinkCustomComponent* InLinkComponent, UObject* InPathingAgent, const FVector& InDestinationPoint);
	virtual void NotifyCustomLinkFinished(class UIDNavLinkCustomComponent* InLinkComponent, UObject* InPathingAgent);

	UPROPERTY(Category = "AI", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDNavLinkCustomComponent> CustomLinkComponent;

#if WITH_EDITORONLY_DATA
	UPROPERTY()
	TObjectPtr<UNavLinkRenderingComponent> CustomLinkRenderComponent;
#endif // WITH_EDITORONLY_DATA
//~ End AI

//~ Begin Components
protected:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> EnterTriggerComponent;
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDSplineComponent> PathSplineComponent;
//~ End Components
	
//~ Begin Interact
public:
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	float GetInteractDuration() const { return InteractDuration; }
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	void SetInteractDuration(float InDuration) { InteractDuration = InDuration; }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	bool CanCharacterInteractWithLadder(const class AIDCharacter_Base* InCharacter, const bool bCheckEnabledState = true) const;

	UPROPERTY(Category = "Interact", BlueprintAssignable, meta = (DisplayName = "On Use Disabled"))
	FCharacterSignature OnUseDisabledDelegate;
	
protected:
	virtual bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const override; // IInteractInterface
	virtual bool OnReceiveInteractFailed(TScriptInterface<IInteractInterface> InSourceInteractInterface) override; // IInteractInterface
	virtual bool OnReceiveInteractFinish(const bool bInWasCancelled) override; // IInteractInterface

	UFUNCTION(Category = "Interact", NetMulticast, UnReliable, BlueprintCallable, BlueprintCosmetic)
	void NetMulticast_OnUseDisabled(class AIDCharacter_Base* InUsedCharacter = nullptr);
	
	UPROPERTY(Category = "Properties | Interact", BlueprintReadWrite, EditAnywhere, meta = (EditCondition = "bInteractable", ClampMin = "0.0"))
	float InteractDuration;

	bool CheckTeamFilter(const class AIDCharacter_Base* InCharacter) const;
	/**
	* If not empty, only this teams are allowed/not allowed to use the ladder, depending on filter rule
	* @see bFilterOnlyForTeams
	*/
	UPROPERTY(Category = "Properties | Interact", BlueprintReadWrite, EditAnywhere)
	TArray<FName> TeamFilterArray;

	/**
	* If true, only teams in TeamFilterArray are allowed to use the ladder
	* If false, all teams not in TeamFilterArray are allowed to use the ladder
	* @see TeamFilterArray
	*/
	UPROPERTY(Category = "Properties | Interact", BlueprintReadWrite, EditAnywhere)
	bool bFilterOnlyForTeams;

	FScriptDelegate LadderOverlapDelegate;
//~ End Interact

//~ Begin Ladder
public:

	UFUNCTION(Category = "Ladder", BlueprintCallable, BlueprintNativeEvent)
	bool CheckOcclusionForCharacter(const class AIDCharacter_Base* InCharacter) const;
	
	UFUNCTION(Category = "Ladder", BlueprintCallable, meta = (KeyWords = "GetCharacterAttachLocation"))
	FVector GetCharacterSplineLocation(const class AIDCharacter_Base* InCharacter) const;

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	bool TryGetCharacterLeaveLocation(class AIDCharacter_Base* InCharacter, FVector& OutLocation)/* const*/;

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	FVector GetLadderDirectionAtLocation(const FVector& InLocation);

	UFUNCTION(Category = "Ladder", BlueprintCallable)
	FVector GetLadderFrontAtLocation(const FVector& InLocation);

	UPROPERTY(Category = "Ladder", BlueprintAssignable, meta = (DisplayName = "On Enter"))
	FCharacterSignature OnEnterDelegate;
	
	UPROPERTY(Category = "Ladder", BlueprintAssignable, meta = (DisplayName = "On Leave"))
	FCharacterSignature OnLeaveDelegate;

	FVector GetVelocityMovedAlongLadderLocation(const FVector& InLocation, float InDeltaSeconds, FVector InVelocity, bool& bOutHitEnd);
protected:
	virtual void NotifyActorBeginOverlap(AActor* InOtherActor) override; // AActor
	virtual void NotifyActorEndOverlap(AActor* InOtherActor) override; // AActor
	void OnUpdateSplineData();

	UPROPERTY(Category = "Properties | Ladder", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.001"))
	FVector2D CharacterCapsuleSize;

	UPROPERTY(Category = "Properties | Ladder", EditAnywhere, BlueprintReadWrite)
	float ClimbSpeedMul;

	UPROPERTY(Category = "Properties | Ladder", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.001"))
	TObjectPtr<UCurveFloat> ClimbAngleSpeedMulCurve;

	float LadderSplineKeyMax;
//~ End Ladder

//~ Begin Debug
public:
#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Properties | Debug", EditAnywhere, Transient)
	bool bShowDebugCapsule;
	
	UPROPERTY(Category = "Properties | Debug", EditAnywhere, meta = (ClampMin = "0.0"))
	float DebugCapsulePosition;

	UPROPERTY(Category = "Properties | Debug", EditAnywhere)
	TArray<TEnumAsByte<EObjectTypeQuery>> DebugCollisionObjectTypes;
protected:
	void DebugCapsuleTraceTick();
	void DebugCapsuleTrace(float InDuration = 0.0f);

	FTimerHandle DebugCapsuleTraceTimerHandle;
#endif // WITH_EDITORONLY_DATA
//~ End Debug
};

// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"
#include "Framework/Types_Blueprints.h"

#include "Prefab_ForceField.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API APrefab_ForceField : public AActor
{
	GENERATED_BODY()
	
public:

	APrefab_ForceField();
	
//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	float FieldWidth;
	
	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	float FieldHeight;
	
	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	float TouchDistance;
	
	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	FVector LeftBaseMeshOffset;
	
	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	FVector RightBaseMeshOffset;
	
	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	FVector FieldMeshOffset;
	
	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USoundBase> LoopSound;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USoundBase> TouchSound;
	
	UPROPERTY(Category = "Toggle", EditInstanceOnly, ReplicatedUsing = OnRep_Activated)
	bool bActivated;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USoundBase> ActivateSound;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USoundBase> DeactivateSound;
//~ End Settings

//~ Begin Components
protected:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> LeftBaseMeshComponent;
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> RightBaseMeshComponent;
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> FieldMeshComponent;
//~ End Components

//~ Begin Toggle
public:
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	bool IsActivated() const { return bActivated; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryActivate();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryDeactivate();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryToggle();
	
	UPROPERTY(Category = "Toggle", BlueprintAssignable, meta = (DisplayName = "On Activate"))
	FDefaultEventSignature OnActivateDelegate;
	
	UPROPERTY(Category = "Toggle", BlueprintAssignable, meta = (DisplayName = "On Deactivate"))
	FDefaultEventSignature OnDeactivateDelegate;
	
protected:
	void UpdateActivated();

	UFUNCTION()
	virtual void OnRep_Activated();
//~ End Toggle

//~ Begin Touch
protected:
	
	UFUNCTION()
	void OnBeginTouch(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult);
	
	UFUNCTION()
	void OnEndTouch(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex);
	
	UPROPERTY(Category = "Properties", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> TouchAreaComponent;
	
	UPROPERTY(Category = "Mesh", EditAnywhere, BlueprintReadOnly)
	FVector TouchAreaOffset;
//~ End Touch
};

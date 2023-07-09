// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDRagdoll.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDRagdoll : public AActor
{
	GENERATED_BODY()

public:

	AIDRagdoll();

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
public:
	
	UFUNCTION(Category = "Initialize", BlueprintCallable)
	void InitializeFromSkeletalMeshComponent(USkeletalMeshComponent* InSkeletalMeshComponent);
//~ End Initialize

//~ Begin Mesh
public:
	
	UFUNCTION(Category = "Mesh", BlueprintCallable)
	USkeletalMeshComponent* GetRagdollMesh() const { return RagdollMesh; }
	
	UFUNCTION(Category = "Mesh", BlueprintCallable)
	USkeletalMeshComponent* GetReferenceSkeletalMesh() const { return ReferenceSkeletalMesh; }
	
	UFUNCTION(Category = "Mesh", BlueprintCallable, meta = (KeyWords = "GetEnablePawnCollision"))
	bool IsPawnCollisionEnabled() const { return bEnablePawnCollision; }
	
	UFUNCTION(Category = "Mesh", BlueprintCallable)
	void SetEnablePawnCollision(const bool bNewValue);
	
protected:
	
	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> RagdollMesh;
	
	UPROPERTY(Category = "Mesh", BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> ReferenceSkeletalMesh;
	
	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	bool bEnablePawnCollision;
//~ End Mesh
};

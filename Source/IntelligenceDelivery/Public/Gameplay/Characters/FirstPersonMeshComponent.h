// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "FirstPersonMeshComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UFirstPersonMeshComponent : public USkeletalMeshComponent
{
	GENERATED_BODY()

public:

	UFirstPersonMeshComponent();

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // UActorComponent
//~ End Initialize
	
//~ Begin FOV
public:	

	//UPROPERTY(Category = FOV, EditAnywhere, BlueprintReadWrite)
	//float OverrideFOV;

protected:
	virtual FMatrix GetRenderMatrix() const override; // UPrimitiveComponent
//~ End FOV
	
//~ Begin Cached
protected:
    UPROPERTY()
    class AIDPlayerController* LocalPlayerController;

    UPROPERTY()
    class AIDPlayerCameraManager* LocalPlayerCameraManager;
//~ End Cached
};

// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/IDLevelActor.h"

#include "MapMeshStatic.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapMeshStatic : public AIDLevelActor
{
	GENERATED_BODY()

public:	

	AMapMeshStatic();

protected:

	//~ Begin AActor Interface
	void BeginPlay() override;
	void PostInitializeComponents() override;
	//~ End AActor Interface

	//~ Begin UObject Interface
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override;
#endif // WITH_EDITOR	
	//~ End UObject Interface

	void UpdateMaterial();

	UFUNCTION()
	virtual void OnSetMaterialIndex(const FString& InInputValue);

	UPROPERTY(Category = "MapActor", VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(Category = "MapActor", EditInstanceOnly, meta = (ArrayClamp = "MaterialArray"))
	int32 MaterialIndex;

	UPROPERTY(Category = "MapActor", EditInstanceOnly)
	TArray<UMaterialInterface*> MaterialArray;
};

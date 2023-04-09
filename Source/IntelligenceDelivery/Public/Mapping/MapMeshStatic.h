// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "MapMeshStatic.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapMeshStatic : public AMappingActor_Base
{
	GENERATED_BODY()

public:	

	AMapMeshStatic();

//~ Begin AActor Interface
protected:
	void BeginPlay() override;
	void PostInitializeComponents() override;
//~ End AActor Interface

//~ Begin UObject Interface
protected:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override;
#endif // WITH_EDITOR	
//~ End UObject Interface

//~ Begin Mesh
protected:

	UPROPERTY(Category = "Properties|Mesh", VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;
//~ End Mesh

//~ Begin Material
protected:
	void UpdateMaterial();

	UFUNCTION()
	virtual void OnSetMaterialIndex(const FString& InInputValue);

	UPROPERTY(Category = "Properties|Material", EditInstanceOnly, meta = (ArrayClamp = "MaterialArray"))
	int32 MaterialIndex;

	UPROPERTY(Category = "Properties|Material", EditInstanceOnly)
	TArray<UMaterialInterface*> MaterialArray;
//~ End Material
};

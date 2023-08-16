// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Materials.h"

#include "GeometryMeshComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UGeometryMeshComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

	friend class AGeometryMesh;
	
public:

	UGeometryMeshComponent();
	
//~ Begin Iniaitlize
protected:
	virtual void OnRegister() override; // UActorComponent
//~ End Initialize
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void CheckForErrors() override; // UObject
#endif // WITH_EDITOR
//~ End Editor
	
//~ Begin Static Mesh
public:
	virtual bool SetStaticMesh(UStaticMesh* InStaticMesh) override; // UStaticMeshComponent
protected:
	virtual bool GetLightMapResolution(int32& OutWidth, int32& OutHeight) const override; // UPrimitiveComponent
	virtual void GetEstimatedLightMapResolution(int32& OutWidth, int32& OutHeight) const override; // UStaticMeshComponent
	
	UPROPERTY(Category = "Static Mesh", EditAnywhere, meta = (ClampMin = "4", ClampMax = "4096", SliderExponent = "2"))
	int32 LightmapResolution;
//~ End Static Mesh

//~ Begin TransformCommon
#if WITH_EDITORONLY_DATA
protected:

	UPROPERTY(Category = "TransformCommon", BlueprintReadOnly, EditAnywhere, Transient, meta = (ClampMin = "-1.0", ClampMax = "1.0"))
	FVector OriginOffset;

	UPROPERTY(Category = "TransformCommon", BlueprintReadOnly, EditAnywhere)
	FBox UnscaledBoudingBox;
#endif // WITH_EDITORONLY_DATA
//~ End TransformCommon
	
//~ Begin Materials
#if WITH_EDITORONLY_DATA
protected:
	UPROPERTY(Category = "Materials", Transient, BlueprintReadOnly, EditAnywhere)
	FGeometryMaterialData MaterialData;

	UPROPERTY(Category = "Materials", BlueprintReadOnly, EditAnywhere)
	uint32 bFixDynamicMaterialInstanceOnMapCheck:1;
#endif // WITH_EDITORONLY_DATA
//~ End Materials
};

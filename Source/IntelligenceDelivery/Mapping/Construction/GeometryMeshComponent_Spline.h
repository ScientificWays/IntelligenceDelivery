// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Materials.h"

#include "GeometryMeshComponent_Spline.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UGeometryMeshComponent_Spline : public USplineMeshComponent
{
	GENERATED_BODY()
	
public:

	UGeometryMeshComponent_Spline();

//~ Begin Iniaitlize
protected:
	virtual void OnRegister() override; // UActorComponent
//~ End Initialize
	
//~ Begin Editor
protected:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void CheckForErrors() override; // UObject
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Mesh
public:
	virtual bool SetStaticMesh(UStaticMesh* InStaticMesh) override; // UStaticMeshComponent
//~ End Mesh

//~ Begin TransformCommon
#if WITH_EDITOR
protected:
	void ResetStartPos();
#endif // WITH_EDITOR
//~ End TransformCommon
	
//~ Begin Materials
#if WITH_EDITORONLY_DATA
protected:
	UPROPERTY(Category = "Materials", Transient, EditInstanceOnly, BlueprintReadOnly)
	FGeometryMaterialData MaterialData;

	UPROPERTY(Category = "Materials", EditInstanceOnly, BlueprintReadOnly)
	uint32 bFixDynamicMaterialInstanceOnMapCheck:1;
#endif // WITH_EDITORONLY_DATA
//~ End Materials
};

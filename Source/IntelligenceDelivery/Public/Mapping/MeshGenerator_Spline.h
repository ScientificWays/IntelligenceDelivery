// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "MeshGenerator_Spline.generated.h"

#if WITH_EDITORONLY_DATA
USTRUCT(BlueprintType)
struct FGeneratorMeshType
{
	GENERATED_BODY()
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	TObjectPtr<UStaticMesh> StaticMesh;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	float OriginOffset = 0.5f;
};
#endif // WITH_EDITORONLY_DATA

/**
 *
 */
UCLASS(NotBlueprintable)
class INTELLIGENCEDELIVERY_API AMeshGenerator_Spline : public AActor
{
	GENERATED_BODY()
	
public:	

	AMeshGenerator_Spline();

//~ Begin Initialize
protected:
	void PostRegisterAllComponents() override; // AActor
//~ End Initialize
	
//~ Begin Editor
#if WITH_EDITOR
public:
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	void GenerateMeshes();
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Mesh
#if WITH_EDITORONLY_DATA
public:
	
	UPROPERTY(Category = Mesh, VisibleAnywhere)
	TObjectPtr<class UIDSplineComponent> SplineComponent;

	UPROPERTY(Category = Mesh, EditInstanceOnly)
	TArray<FGeneratorMeshType> MeshTypeArray;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	float MeshDistanceOffset;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	float MeshHeightOffset;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	FRotator MeshRotationOffset;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	TEnumAsByte<ESplineMeshAxis::Type> MeshForwardAxis;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	FVector MeshScale;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	int32 RandomSeed;
	
	UPROPERTY(Category = Mesh, EditInstanceOnly)
	float RandomYawAdditiveMax;
#endif // WITH_EDITORONLY_DATA
//~ End Mesh
};

// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "MeshGenerator_Spline.generated.h"

USTRUCT(BlueprintType)
struct FGeneratorMeshType
{
	GENERATED_BODY()
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	TObjectPtr<UStaticMesh> StaticMesh;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	float OriginOffset = 0.5f;
};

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
	
	UPROPERTY(Category = "Mesh", VisibleAnywhere)
	TObjectPtr<class UIDSplineComponent> SplineComponent;

	UPROPERTY(Category = "Mesh", EditAnywhere)
	TArray<FGeneratorMeshType> MeshTypeArray;
	
	UPROPERTY(Category = "Mesh", EditAnywhere, meta = (EditCondition = "!bUseOverrideMeshDistance"))
	float MeshDistanceOffset;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	float MeshHeightOffset;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	FRotator MeshRotationOffset;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	TEnumAsByte<ESplineMeshAxis::Type> MeshForwardAxis;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	FVector MeshScale;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	uint32 bUseOverrideMeshDistance:1;
	
	UPROPERTY(Category = "Mesh", EditAnywhere, meta = (EditCondition = "bUseOverrideMeshDistance"))
	float OverrideMeshDistance;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	bool bMeshesCanEverAffectNavigation;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	int32 MaxMeshes;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	int32 RandomSeed;
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	float RandomYawAdditiveMax;
	
	UPROPERTY(Category = "Mesh", EditAnywhere, meta = (ClampMin = "4", ClampMax = "4096", SliderExponent = "2"))
	int32 LightmapResolution;
#endif // WITH_EDITORONLY_DATA
//~ End Mesh
};

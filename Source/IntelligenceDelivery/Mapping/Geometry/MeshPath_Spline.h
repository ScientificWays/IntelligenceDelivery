// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "MeshPath_Spline.generated.h"

USTRUCT(BlueprintType)
struct FSplinePointData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Transform", EditAnywhere, BlueprintReadWrite)
	FVector2D StartScale = FVector2D(1.0f, 1.0f);
		
	UPROPERTY(Category = "Transform", EditAnywhere, BlueprintReadWrite)
	float StartRoll = 0.0f;
};

UCLASS(NotBlueprintable)
class INTELLIGENCEDELIVERY_API AMeshPath_Spline : public AActor
{
	GENERATED_BODY()
	
public:	

	AMeshPath_Spline();

//~ Begin Initialize
protected:
	void PostRegisterAllComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
public:
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	void UpdateSplineMeshComponents();
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Mesh
#if WITH_EDITORONLY_DATA
public:
	
	UPROPERTY(Category = "Mesh", EditAnywhere)
	TObjectPtr<class UIDSplineComponent> SplineComponent;
	
	UPROPERTY(Category = "Mesh", EditInstanceOnly)
	TObjectPtr<UStaticMesh> StaticMesh;

protected:

	UPROPERTY(Category = "Mesh", EditAnywhere, EditFixedSize)
	TArray<FSplinePointData> SplinePointDataArray;
	
	UPROPERTY(Category = "Mesh", EditAnywhere, meta = (ClampMin = "4", ClampMax = "4096", SliderExponent = "2"))
	int32 LightmapResolution;
#endif // WITH_EDITORONLY_DATA
//~ End Mesh
};

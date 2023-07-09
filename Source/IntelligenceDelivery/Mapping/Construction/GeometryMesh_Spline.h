// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GeometryMesh_Spline.generated.h"

/**
*
*/
UCLASS(NotBlueprintable)
class INTELLIGENCEDELIVERY_API AGeometryMesh_Spline : public ASplineMeshActor
{
	GENERATED_BODY()
		
public:

	AGeometryMesh_Spline(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
protected:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor
	
//~ Begin Components
protected:

	UPROPERTY(Category = "Components", BlueprintReadOnly)
	TObjectPtr<class UGeometryMeshComponent_Spline> SplineGeometryMeshComponent;
//~ End Components
	
//~ Begin TransformCommon
protected:

	//UFUNCTION(Category = "TransformCommon", BlueprintCallable)
	//void ResetRelativeScale3D();
//~ End TransformCommon
};

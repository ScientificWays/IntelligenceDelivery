// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GeometryMesh.generated.h"

/**
*
*/
UCLASS(NotBlueprintable)
class INTELLIGENCEDELIVERY_API AGeometryMesh : public AStaticMeshActor
{
	GENERATED_BODY()

public:

	AGeometryMesh(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
protected:
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	void CheckForErrors() override; // UObject
#endif // WITH_EDITOR	
//~ End Editor
	
//~ Begin Components
protected:

	UPROPERTY(Category = Components, BlueprintReadOnly)
	TObjectPtr<class UGeometryMeshComponent> GeometryMeshComponent;
//~ End Components
};

// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "DebugPointTeleport.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ADebugPointTeleport : public AMappingActor_Base
{
	GENERATED_BODY()

public:

	ADebugPointTeleport();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Properties
public:

	UFUNCTION(BlueprintCallable)
	const FName& GetTeleportDebugLabel() const { return TeleportDebugLabel; }
protected:

	UPROPERTY(Category = "Properties", EditInstanceOnly)
	FName TeleportDebugLabel;
//~ End Properties
};

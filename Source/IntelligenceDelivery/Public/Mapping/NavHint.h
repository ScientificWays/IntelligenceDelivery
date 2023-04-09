// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "NavHint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ANavHint : public AMappingActor_Base
{
	GENERATED_BODY()
	
public:	

	ANavHint();

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize
};

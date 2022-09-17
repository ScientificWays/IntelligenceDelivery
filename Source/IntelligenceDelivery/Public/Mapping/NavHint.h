// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/IDLevelActor.h"

#include "NavHint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ANavHint : public AIDLevelActor
{
	GENERATED_BODY()
	
public:	

	ANavHint();

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize
};

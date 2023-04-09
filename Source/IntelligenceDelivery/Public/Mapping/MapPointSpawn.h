// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "MapPointSpawn.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapPointSpawn : public AMappingActor_Base
{
	GENERATED_BODY()

public:

	AMapPointSpawn();

	UFUNCTION(BlueprintCallable, meta = (AutoCreateRefTerm = InTeamName))
	bool HasTeam(const FName& InTeamName) const
	{
		return TeamSet.Contains(InTeamName);
	}

protected:

	//~ Begin AActor Interface
	void PostInitializeComponents() override;
	//~ End AActor Interface

	UPROPERTY(EditInstanceOnly, Category = "Properties")
	TSet<FName> TeamSet;
};

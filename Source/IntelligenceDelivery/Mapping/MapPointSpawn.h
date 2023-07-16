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

	AMapPointSpawn(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Team
public:
	
	UFUNCTION(Category = "Team", BlueprintCallable)
	const TSet<FName>& GetTeamSet() const { return TeamSet; }
	
	UFUNCTION(BlueprintCallable, meta = (AutoCreateRefTerm = InTeamName))
	bool HasTeam(const FName& InTeamName) const { return TeamSet.Contains(InTeamName); }

protected:

	UPROPERTY(Category = "Properties | Team", EditInstanceOnly)
	TSet<FName> TeamSet;
//~ End Team
};

// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "Interfaces/PercentageInterface.h"

#include "MapPointSpawn.generated.h"

/**
 *	Intelligence Delivery specific actor for spawn points.
 *	Supports teams, percentage, and some other quality of life features.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapPointSpawn : public AMappingActor_Base, public IPercentageInterface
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
	
	UFUNCTION(BlueprintCallable)
	bool HasTeam(const FName& InTeamName) const { return TeamSet.Contains(InTeamName); }

protected:

	UPROPERTY(Category = "Properties", EditAnywhere)
	TSet<FName> TeamSet;
//~ End Team
	
//~ Begin Properties
public:
	virtual float K2_GetPercentageMin_Implementation() const override { return MinPercentage; } // IPercentageInterface
	virtual float K2_GetPercentageMax_Implementation() const override { return MaxPercentage; } // IPercentageInterface
	virtual void K2_SetPercentageMin_Implementation(float InValue) override { MinPercentage = InValue; } // IPercentageInterface
	virtual void K2_SetPercentageMax_Implementation(float InValue) override { MaxPercentage = InValue; } // IPercentageInterface
	virtual bool K2_SkipForProcedural_Implementation() const override { return bSkipForProcedural; } // IPercentageInterface
protected:
	
	UPROPERTY(Category = "Properties", EditInstanceOnly, meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float MinPercentage;

	UPROPERTY(Category = "Properties", EditInstanceOnly, meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float MaxPercentage;

	UPROPERTY(Category = "Properties", EditInstanceOnly)
	bool bSkipForProcedural;
//~ End Properties
};

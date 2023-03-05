// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Ladder_Base.generated.h"

UCLASS()
class INTELLIGENCEDELIVERY_API ALadder_Base : public AActor
{
	GENERATED_BODY()
	
public:	

	ALadder_Base();

//~ Begin Initialize
protected:

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
//~ End Initialize

//~ Begin Components
protected:

	UPROPERTY(Category = "Components", BlueprintReadOnly, VisibleAnywhere)
	class USceneComponent* RootSceneComponent;

	UPROPERTY(Category = "Components", BlueprintReadOnly, VisibleAnywhere)
	class UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(Category = "Components", BlueprintReadOnly, VisibleAnywhere)
	class UBoxComponent* BoxComponent;

	UPROPERTY(Category = "Components", BlueprintReadOnly, VisibleAnywhere)
	class UArrowComponent* ArrowComponent;
//~ End Components
};

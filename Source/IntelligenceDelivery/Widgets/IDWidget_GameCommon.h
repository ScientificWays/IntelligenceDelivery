// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDWidget_GameCommon.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_GameCommon : public UUserWidget
{
	GENERATED_BODY()
		
//~ Begin Initialize
protected:
	virtual void NativeOnInitialized() override; // UUserWidget
//~ End Initialize

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDGameInstance> IDGameInstance;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDLocalPlayer> OwnerIDLocalPlayer;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerController> OwnerIDPlayerController;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> OwnerIDPlayerState;
//~ End Cached
};

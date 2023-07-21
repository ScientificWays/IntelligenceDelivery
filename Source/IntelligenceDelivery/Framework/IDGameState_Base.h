// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDGameState_Base.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FSendChatMessageSignature, class AIDPlayerState*, InSenderPlayerState, const FString&, InMessageString, const bool, bTeamOnly);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDGameState_Base : public AGameStateBase
{
	GENERATED_BODY()

public:

	AIDGameState_Base();
	
//~ Begin Initialize
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Players
protected:
	virtual void AddPlayerState(APlayerState* InPlayerState) override; // AGameStateBase
	virtual void RemovePlayerState(APlayerState* InPlayerState) override; // AGameStateBase
//~ End Players

//~ Begin Chat
public:
	/**
	 * Use this to clean and moderate user messages. It is called both on sender client and server,
	 * consider this when making changes that should not be applied twice by checking authority.
	 * @param	InMessageString		sent message string
	 * @param	bTeamOnly			desired to be shown only for team members, by default check happens only in UMG widget
	 * @return	Modified message string
	 */
	UFUNCTION(Category = "Chat", BlueprintNativeEvent, meta = (DisplayName = "ModifyChatMessage"))
	FString K2_ModifyChatMessage(class AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly) const;
	
	UFUNCTION(NetMulticast, UnReliable)
	void NetMulticast_OnSendChatMessage(class AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly);
	
	UPROPERTY(Category = "Chat", BlueprintAssignable, meta = (DisplayName = "OnSendChatMessage"))
	FSendChatMessageSignature OnSendChatMessageDelegate;
	
	UPROPERTY(Category = "Chat", BlueprintReadWrite, EditDefaultsOnly)
	int32 ChatMessageLengthLimit;
//~ End Chat
};

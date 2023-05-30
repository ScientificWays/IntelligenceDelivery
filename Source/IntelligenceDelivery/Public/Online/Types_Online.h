// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Online.generated.h"

UENUM(Blueprintable)
enum class ESteamAvatarSize : uint8
{
	Invalid = 0,
	Small = 1,
	Medium = 2,
	Large = 3
};

UENUM()
enum class ESteamResultExec : uint8
{
	Success,
	NotLoaded,
	Failed
};

/*USTRUCT(BlueprintType)
struct FSteamID
{
	GENERATED_BODY()

	CSteamID Data;

	FSteamID() : Data(CSteamID()) {};
	FSteamID(CSteamID& InData) : Data(InData) {}
	FSteamID(const CSteamID& InData) : Data(InData) {}

	explicit FSteamID(const FUniqueNetIdPtr& InUniqueNetId) : Data(*(uint64*)InUniqueNetId->GetBytes()) {}

	operator CSteamID() { return Data; }
	operator const CSteamID() const { return Data; }

	FORCEINLINE bool operator==(const FSteamID& InOther) const { return Data == InOther.Data; }
	FORCEINLINE bool operator!=(const FSteamID& InOther) const { return !(*this == InOther); }

	bool IsValid() const { return Data.IsValid(); }
};*/

// Couldn't use the default one as it is not exposed to other modules
// Helper class for various methods to reduce the call hierarchy
struct FOnlineSubsystemBPCallHelperExposed
{
	FOnlineSubsystemBPCallHelperExposed(const TCHAR* InCallFunctionContext, UWorld* InWorld, FName InSystemName = NAME_None)
		: OnlineSub(Online::GetSubsystem(InWorld, InSystemName))
		, FunctionContext(InCallFunctionContext)
	{
		if (OnlineSub == nullptr)
		{
			FFrame::KismetExecutionMessage(*FString::Printf(TEXT("%s - Invalid or uninitialized OnlineSubsystem"), FunctionContext), ELogVerbosity::Warning);
		}
	}

	void QueryIDFromPlayerController(APlayerController* InPlayerController)
	{
		UserID.Reset();

		if (APlayerState* PlayerState = (InPlayerController != NULL) ? InPlayerController->PlayerState : NULL)
		{
			UserID = PlayerState->GetUniqueId().GetUniqueNetId();

			if (!UserID.IsValid())
			{
				FFrame::KismetExecutionMessage(*FString::Printf(TEXT("%s - Cannot map local player to unique net ID"), FunctionContext), ELogVerbosity::Warning);
			}
		}
		else
		{
			FFrame::KismetExecutionMessage(*FString::Printf(TEXT("%s - Invalid player state"), FunctionContext), ELogVerbosity::Warning);
		}
	}

	bool IsValid() const
	{
		return UserID.IsValid() && (OnlineSub != nullptr);
	}

public:

	//TSharedPtr<const FUniqueNetId>& GetUniqueNetId()

	TSharedPtr</*class*/ const FUniqueNetId> UserID;

	IOnlineSubsystem* const OnlineSub;

	const TCHAR* FunctionContext;
};

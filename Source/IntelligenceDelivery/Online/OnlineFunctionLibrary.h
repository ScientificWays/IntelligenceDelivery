// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Online/Types_Online.h"
#include "Online/Types_SteamAPI.h"

#include "OnlineFunctionLibrary.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogSteamUser, Log, All);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UOnlineFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
//~ Begin UniqueNetId
public:

	UFUNCTION(Category = "UniqueNetId", BlueprintCallable, BlueprintPure)
	static bool IsValidUniqueNetId(const FUniqueNetIdRepl& InUniqueNetId);

	UFUNCTION(Category = "UniqueNetId", BlueprintCallable, BlueprintPure)
	static bool IsEqualUniqueNetId(const FUniqueNetIdRepl& InFirst, const FUniqueNetIdRepl& InSecond);
	
	UFUNCTION(Category = "UniqueNetId", BlueprintCallable, BlueprintPure)
	static bool IsNotEqualUniqueNetId(const FUniqueNetIdRepl& InFirst, const FUniqueNetIdRepl& InSecond);

	UFUNCTION(Category = "UniqueNetId", BlueprintCallable)
	static void ResetUniqueNetId(UPARAM(ref) FUniqueNetIdRepl& InOutUniqueNetId);
	
	static CSteamID UniqueNetIdToSteamID(const FUniqueNetIdRepl& InUniqueNetId);
//~ End UniqueNetId

//~ Begin NetMode
public:
	
	UFUNCTION(Category = "NetMode", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWorldContextObject"))
	static bool IsClient(const UObject* InWorldContextObject);

	UFUNCTION(Category = "NetMode", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWorldContextObject"))
	static bool IsListenServer(const UObject* InWorldContextObject);

	UFUNCTION(Category = "NetMode", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWorldContextObject"))
	static bool IsMultiplayer(const UObject* InWorldContextObject);
//~ End NetMode

//~ Begin SteamID
public:

	/*UFUNCTION(Category = "Steam | SteamID", BlueprintCallable, BlueprintPure)
	static bool IsValidSteamID(const FSteamID& InSteamID);
	
	UFUNCTION(Category = "Steam | SteamID", BlueprintCallable, BlueprintPure)
	static bool IsEqualSteamID(const FSteamID& InFirst, const FSteamID& InSecond);
	
	UFUNCTION(Category = "Steam | SteamID", BlueprintCallable, BlueprintPure)
	static bool IsNotEqualSteamID(const FSteamID& InFirst, const FSteamID& InSecond);
	
	UFUNCTION(Category = "Steam | SteamID", BlueprintCallable)
	static void ResetSteamID(UPARAM(ref) FSteamID& InOutSteamID);*/
//~ End SteamID
	
//~ Begin Users
public:
	
	UFUNCTION(Category = "Steam | Users", BlueprintCallable)
	static bool RequestSteamUserInfo(const FUniqueNetIdRepl& InUniqueNetId, bool bRequireNameOnly, bool& bAlreadyLoaded);
	
	//UFUNCTION(Category = "Steam | Users", BlueprintCallable, BlueprintPure)
	//static void GetLocalUserSteamID(CSteamID& OutSteamID);
	
	UFUNCTION(Category = "Steam | Users", BlueprintCallable, meta = (ExpandEnumAsExecs = "InOutResultExec"))
	static void GetSteamUserPersonaName(const FUniqueNetIdRepl& InUniqueNetId, ESteamResultExec& InOutResultExec, FString& OutName);

	UFUNCTION(Category = "Steam | Users", BlueprintCallable, meta = (WorldContext = "InWorldContextObject", ExpandEnumAsExecs = "InOutResultExec"))
	static UTexture2D* GetSteamUserAvatar(const UObject* InWorldContextObject, const FUniqueNetIdRepl& InUniqueNetId, ESteamAvatarSize InAvatarSize, ESteamResultExec& InOutResultExec);
//~ End Users
};

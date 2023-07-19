// Scientific Ways

#include "Online/OnlineFunctionLibrary.h"

#include "Framework/IDGameInstance.h"

DEFINE_LOG_CATEGORY(LogSteamUser);

//~ Begin UniqueNetId
bool UOnlineFunctionLibrary::IsValidUniqueNetId(const FUniqueNetIdRepl& InUniqueNetId)
{
	return InUniqueNetId.IsValid();
}

bool UOnlineFunctionLibrary::IsEqualUniqueNetId(const FUniqueNetIdRepl& InFirst, const FUniqueNetIdRepl& InSecond)
{
	return InFirst == InSecond;
}

bool UOnlineFunctionLibrary::IsNotEqualUniqueNetId(const FUniqueNetIdRepl& InFirst, const FUniqueNetIdRepl& InSecond)
{
	return InFirst != InSecond;
}

void UOnlineFunctionLibrary::ResetUniqueNetId(FUniqueNetIdRepl& InOutUniqueNetId)
{
	InOutUniqueNetId = FUniqueNetIdRepl();
}

CSteamID UOnlineFunctionLibrary::UniqueNetIdToSteamID(const FUniqueNetIdRepl& InUniqueNetId)
{
	FUniqueNetIdPtr UniqueNetIdPtr = InUniqueNetId.GetV1();

	if (!UniqueNetIdPtr.IsValid())
	{
		return CSteamID();
	}
	return CSteamID(*(uint64*)UniqueNetIdPtr->GetBytes());
}
//~ End UniqueNetId

//~ Begin NetMode
bool UOnlineFunctionLibrary::IsClient(const UObject* InWorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::Assert);
	return World->IsNetMode(ENetMode::NM_Client);
}

bool UOnlineFunctionLibrary::IsListenServer(const UObject* InWorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::Assert);
	return World->IsNetMode(ENetMode::NM_ListenServer);
}

bool UOnlineFunctionLibrary::IsMultiplayer(const UObject* InWorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::Assert);
	return !World->IsNetMode(ENetMode::NM_Standalone);
}
//~ End NetMode

//~ Begin SteamID
/*bool UOnlineFunctionLibrary::IsValidSteamID(const FSteamID& InSteamID)
{
	return InSteamID.IsValid();
}

bool UOnlineFunctionLibrary::IsEqualSteamID(const FSteamID& InFirst, const FSteamID& InSecond)
{
	return InFirst == InSecond;
}

bool UOnlineFunctionLibrary::IsNotEqualSteamID(const FSteamID& InFirst, const FSteamID& InSecond)
{
	return InFirst != InSecond;
}

void UOnlineFunctionLibrary::ResetSteamID(FSteamID& InOutSteamID)
{
	InOutSteamID = FSteamID();
}*/
//~ End SteamID

//~ Begin Users
bool UOnlineFunctionLibrary::RequestSteamUserInfo(const FUniqueNetIdRepl& InUniqueNetId, bool bRequireNameOnly, bool& bAlreadyLoaded)
{
	CSteamID SteamID = UniqueNetIdToSteamID(InUniqueNetId);

	if (!SteamID.IsValid())
	{
		UE_LOG(LogSteamUser, Error, TEXT("RequestSteamFriendInfo() Bad UniqueNetId!"));
		return false;
	}
	if (SteamAPI_Init())
	{
		bAlreadyLoaded = !SteamFriends()->RequestUserInformation(SteamID, bRequireNameOnly);
		return true;
	}
	UE_LOG(LogSteamUser, Error, TEXT("RequestSteamFriendInfo() SteamAPI_Init() == false!"));
	return false;
}

/*void UOnlineFunctionLibrary::GetLocalUserSteamID(CSteamID& OutSteamID)
{
	if (SteamAPI_Init())
	{
		OutSteamID = SteamUser()->GetSteamID();
	}
	UE_LOG(LogSteamUser, Error, TEXT("GetLocalSteamUserUniqueNetIdString() SteamAPI_Init() == false!"));
}*/

void UOnlineFunctionLibrary::GetSteamUserPersonaName(const FUniqueNetIdRepl& InUniqueNetId, ESteamResultExec& InOutResultExec, FString& OutName)
{
	CSteamID SteamID = UniqueNetIdToSteamID(InUniqueNetId);

	if (!SteamID.IsValid())
	{
		UE_LOG(LogSteamUser, Error, TEXT("GetSteamUserPersonaName() Bad UniqueNetId!"));
	}
	else if (SteamAPI_Init())
	{
		const char* PersonaNameData = SteamFriends()->GetFriendPersonaName(SteamID);
		OutName = FString(UTF8_TO_TCHAR(PersonaNameData));

		if (OutName == TEXT(""))
		{
			InOutResultExec = ESteamResultExec::Failed;
		}
		else if (OutName == TEXT("[unknown]"))
		{
			InOutResultExec = ESteamResultExec::NotLoaded;
		}
		else
		{
			InOutResultExec = ESteamResultExec::Success;
		}
	}
	else
	{
		UE_LOG(LogSteamUser, Error, TEXT("GetSteamUserPersonaName() SteamAPI_Init() == false"));
	}
}

UTexture2D* UOnlineFunctionLibrary::GetSteamUserAvatar(const UObject* InWorldContextObject, const FUniqueNetIdRepl& InUniqueNetId, ESteamAvatarSize InAvatarSize, ESteamResultExec& InOutResultExec)
{
	CSteamID SteamID = UniqueNetIdToSteamID(InUniqueNetId);

	if (!SteamID.IsValid())
	{
		UE_LOG(LogSteamUser, Error, TEXT("GetSteamUserAvatar() Bad UniqueNetId!"));
	}
	else if (SteamAPI_Init())
	{
		int ImageDescriptor = 0;

		switch (InAvatarSize)
		{
			case ESteamAvatarSize::Small: ImageDescriptor = SteamFriends()->GetSmallFriendAvatar(SteamID); break;
			case ESteamAvatarSize::Medium: ImageDescriptor = SteamFriends()->GetMediumFriendAvatar(SteamID); break;
			case ESteamAvatarSize::Large: ImageDescriptor = SteamFriends()->GetLargeFriendAvatar(SteamID); break;
			default: break;
		}
		if (ImageDescriptor == -1)
		{
			InOutResultExec = ESteamResultExec::NotLoaded;
			return nullptr;
		}
		check(InWorldContextObject && InWorldContextObject->GetWorld());
		UIDGameInstance* IDGameInstance = InWorldContextObject->GetWorld()->GetGameInstance<UIDGameInstance>();
		check(IDGameInstance);

		if (UTexture2D** CachedAvatar = IDGameInstance->GetUserAvatarPtrFromCacheMap(ImageDescriptor))
		{
			UE_LOG(LogSteamUser, Log, TEXT("GetSteamUserAvatar() Using cached avatar for descriptor %i"), ImageDescriptor);

			InOutResultExec = ESteamResultExec::Success;
			return *CachedAvatar;
		}
		uint32 ImageWidth = 0u;
		uint32 ImageHeight = 0u;
		
		if (SteamUtils()->GetImageSize(ImageDescriptor, &ImageWidth, &ImageHeight))
		{
			// Get the actual raw RGBA data from Steam and turn it into a texture
			const int ImageSizeInBytes = 4 * ImageHeight * ImageWidth;
			uint8* ImageBufferRGBA = new uint8[ImageSizeInBytes];

			SteamUtils()->GetImageRGBA(ImageDescriptor, ImageBufferRGBA, ImageSizeInBytes);

			UTexture2D* AvatarTexture = UTexture2D::CreateTransient(ImageWidth, ImageHeight, PF_R8G8B8A8);

			uint8* AvatarMip0Data = (uint8*)AvatarTexture->GetPlatformData()->Mips[0].BulkData.Lock(LOCK_READ_WRITE);
			FMemory::Memcpy(AvatarMip0Data, (void*)ImageBufferRGBA, ImageSizeInBytes);
			AvatarTexture->GetPlatformData()->Mips[0].BulkData.Unlock();

			delete[] ImageBufferRGBA; // Don't forget to free the memory!

			AvatarTexture->PlatformData->SetNumSlices(1);
			AvatarTexture->NeverStream = true;

			AvatarTexture->UpdateResource();

			IDGameInstance->AddUserAvatarToCacheMap(ImageDescriptor, AvatarTexture);
			UE_LOG(LogSteamUser, Log, TEXT("GetSteamUserAvatar() Cached avatar for descriptor %i"), ImageDescriptor);

			InOutResultExec = ESteamResultExec::Success;
			return AvatarTexture;
		}
		else
		{
			UE_LOG(LogSteamUser, Error, TEXT("GetSteamUserAvatar() Bad steam avatar size (%u, %u), descriptor %i!"), ImageWidth, ImageHeight, ImageDescriptor);
		}
		InOutResultExec = ESteamResultExec::Failed;
		return nullptr;
	}
	else
	{
		UE_LOG(LogSteamUser, Error, TEXT("GetSteamUserAvatar() SteamAPI_Init() == false"));
	}
	InOutResultExec = ESteamResultExec::Failed;
	return nullptr;
}
//~ End Users

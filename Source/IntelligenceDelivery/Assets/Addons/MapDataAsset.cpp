// Scientific Ways

#include "Assets/Addons/MapDataAsset.h"

UMapDataAsset::UMapDataAsset()
{

}

//~ Begin Info
bool UMapDataAsset::CanSupportGameMode(const FString& InGameModeName) const
{
	for (const FString& SamplePrefix : SupportedGameModesPrefixSet)
	{
		if (InGameModeName.StartsWith(SamplePrefix))
		{
			return true;
		}
	}
	return false;
}
//~ End Info

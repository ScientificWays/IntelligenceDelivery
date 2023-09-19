// Scientific Ways

#include "Input/IDInputUserSettings.h"

#include "Framework/IDLocalPlayer.h"

//~ Begin Initialize
void UIDInputUserSettings::Initialize(ULocalPlayer* InLocalPlayer) // UEnhancedInputUserSettings
{
	Super::Initialize(InLocalPlayer);

	UIDLocalPlayer* IDLocalPlayer = Cast<UIDLocalPlayer>(InLocalPlayer);
	RegisterInputMappingContexts(IDLocalPlayer->GetMappableInputContextSet());
}
//~ End Initialize
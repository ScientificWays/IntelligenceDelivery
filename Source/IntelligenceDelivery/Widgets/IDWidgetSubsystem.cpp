// Scientific Ways

#include "Widgets/IDWidgetSubsystem.h"

UIDWidgetSubsystem::UIDWidgetSubsystem()
{

}

UIDWidgetSubsystem* UIDWidgetSubsystem::Get(const UObject* InWCO)
{
	if (InWCO == nullptr)
	{
		return nullptr;
	}
	const UWorld* World = InWCO->GetWorld();

	if (World == nullptr || World->bIsTearingDown)
	{
		return nullptr;
	}
	return World->GetSubsystem<UIDWidgetSubsystem>();
}

//~ Begin Initialize
void UIDWidgetSubsystem::Initialize(FSubsystemCollectionBase& InCollection) // USubsystem
{
	Super::Initialize(InCollection);

	ViewportResizedEventHandle = FViewport::ViewportResizedEvent.AddUObject(this, &UIDWidgetSubsystem::OnViewportResizedCallback);
}

void UIDWidgetSubsystem::Deinitialize() // USubsystem
{
	Super::Deinitialize();

	FViewport::ViewportResizedEvent.Remove(ViewportResizedEventHandle);
}
//~ End Initialize

//~ Begin Viewport
void UIDWidgetSubsystem::OnViewportResizedCallback(FViewport* InViewportPtr, uint32 InIndex)
{
	OnViewportResized.Broadcast();
}
//~ End Viewport

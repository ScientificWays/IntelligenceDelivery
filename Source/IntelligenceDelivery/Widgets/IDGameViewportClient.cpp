// Scientific Ways

#include "Widgets/IDGameViewportClient.h"

#include "Engine/Canvas.h"

UIDGameViewportClient::UIDGameViewportClient()
{

}

UIDGameViewportClient* UIDGameViewportClient::GetIDGameViewportClient(const UObject* InWorldContextObject)
{
	if (UWorld* World = InWorldContextObject ? InWorldContextObject->GetWorld() : nullptr)
	{
		return Cast<UIDGameViewportClient>(World->GetGameViewport());
	}
	return nullptr;
}

void UIDGameViewportClient::PostRender(UCanvas* InCanvas)
{
	Super::PostRender(InCanvas);
	DrawScreenGlobalFade(InCanvas);
}

void UIDGameViewportClient::ClearGlobalFade()
{
	bGlobalFade = false;
}

void UIDGameViewportClient::ToggleGlobalFade(const float InDuration, const bool bFadeIn)
{
	if (World)
	{
		bGlobalFade = true;
		bGlobalFadeIn = bFadeIn;
		GlobalFadeDuration = InDuration;
		GlobalFadeStartTime = World->GetTimeSeconds();
	}
}

void UIDGameViewportClient::DrawScreenGlobalFade(UCanvas* InCanvas)
{
	if (bGlobalFade)
	{
		if (World)
		{
			const float Time = World->GetTimeSeconds();
			const float Alpha = FMath::Clamp((Time - GlobalFadeStartTime) / GlobalFadeDuration, 0.0f, 1.0f);

			if (Alpha == 1.0f && !bGlobalFadeIn)
			{
				bGlobalFade = false;
			}
			else
			{
				FColor OldColor = InCanvas->DrawColor;
				FLinearColor FadeColor = FLinearColor::Black;
				FadeColor.A = bGlobalFadeIn ? Alpha : 1.0f - Alpha;
				InCanvas->DrawColor = FadeColor.ToFColor(true);
				InCanvas->DrawTile(InCanvas->DefaultTexture, 0, 0, InCanvas->ClipX, InCanvas->ClipY, 0, 0, InCanvas->DefaultTexture->GetSizeX(), InCanvas->DefaultTexture->GetSizeY());
				InCanvas->DrawColor = OldColor;
			}
		}
	}
}

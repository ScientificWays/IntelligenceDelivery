// Scientific Ways

#pragma once

#include "CoreMinimal.h"

#include "CommonGameViewportClient.h"

#include "IDGameViewportClient.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDGameViewportClient : public UCommonGameViewportClient
{
	GENERATED_BODY()
	
public:

	UIDGameViewportClient();
    
	UFUNCTION(Category = "GameViewport", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWorldContextObject", KeyWords = "GetGameViewportClient"))
	static UIDGameViewportClient* GetIDGameViewportClient(const UObject* InWorldContextObject);

//~ Begin Render
protected:
    /**
     * Called after rendering the player views and HUDs to render menus, the console, etc.
     * This is the last rendering call in the render loop
     *
     * @param InCanvas  The canvas to use for rendering.
     */
    virtual void PostRender(UCanvas* InCanvas) override;
//~ End Render

//~ Begin Fade
public:

    /** Clear fading state */
    virtual void ClearGlobalFade();

    /** Used for Fade to and from black */
    UFUNCTION(Category = "Fade", BlueprintCallable)
    virtual void ToggleGlobalFade(const float InDuration, const bool bFadeIn);

    /** Does the actual screen fading */
    void DrawScreenGlobalFade(UCanvas* InCanvas);

private:
    uint32 bGlobalFade:1;
    uint32 bGlobalFadeIn:1;
    float GlobalFadeAlpha;
    float GlobalFadeStartTime;
    float GlobalFadeDuration;
//~ End Fade
};

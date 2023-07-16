// Scientific Ways

#include "Widgets/IDWidget_HUD.h"

UIDWidget_HUD::UIDWidget_HUD()
{

}

//~ Begin Visibility
void UIDWidget_HUD::K2_UpdateHUDVisibility_Implementation(const bool bVisible)
{
	SetVisibility(bVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}
//~ End Visibility
// Scientific Ways

#include "Mapping/IDSplineComponent.h"

//~ Begin Update
void UIDSplineComponent::UpdateSpline()
{
	Super::UpdateSpline();

#if WITH_EDITOR
	OnUpdateDelegate.Execute();
#endif // WITH_EDITOR
}
//~ End Update

// Scientific Ways

#include "Assets/Inventory/WeaponDataAsset.h"

UWeaponDataAsset::UWeaponDataAsset()
{

}

//~ Begin Editor
#if WITH_EDITOR
void UWeaponDataAsset::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, UniqueName))
		{

		}
	}
}

EDataValidationResult UWeaponDataAsset::IsDataValid(FDataValidationContext& InContext) const // UObject
{
	EDataValidationResult Result = Super::IsDataValid(InContext);

	/*if (bHasPickup && AbilityDrop == nullptr)
	{
		InContext.AddError(FText(LOCTEXT("NoDropAbility", "Weapon has pickup but Drop ability is invalid.")));
		Result = EDataValidationResult::Invalid;
	}*/
	return Result;
}
#endif
//~ End Editor

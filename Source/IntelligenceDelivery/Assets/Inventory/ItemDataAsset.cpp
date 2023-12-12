// Scientific Ways

#include "Assets/Inventory/ItemDataAsset.h"

#include "Misc/DataValidation.h"

#define LOCTEXT_NAMESPACE "ItemDataAsset"

UItemDataAsset::UItemDataAsset()
{

}

//~ Begin Editor
#if WITH_EDITOR
void UItemDataAsset::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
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

EDataValidationResult UItemDataAsset::IsDataValid(FDataValidationContext& InContext) const // UObject
{
	EDataValidationResult Result = Super::IsDataValid(InContext);

	if (UniqueName.IsNone())
	{
		InContext.AddError(FText(LOCTEXT("NoUniqueName", "UniqueName is none.")));
		Result = EDataValidationResult::Invalid;
	}
	return Result;
}
#endif
//~ End Editor

#undef LOCTEXT_NAMESPACE

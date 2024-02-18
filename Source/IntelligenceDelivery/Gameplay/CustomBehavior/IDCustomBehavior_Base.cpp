// Scientific Ways

#include "Gameplay/CustomBehavior/IDCustomBehavior_Base.h"

#define LOCTEXT_NAMESPACE "IDCustomBehavior"

UIDCustomBehavior_Base::UIDCustomBehavior_Base()
{
	bInstanced = false;
}

//~ Begin Editor
#if WITH_EDITOR
EDataValidationResult UIDCustomBehavior_Base::IsDataValid(FDataValidationContext& InContext) const // UObject
{
	EDataValidationResult Result = Super::IsDataValid(InContext);
	return Result;
}
#endif
//~ End Editor

//~ Begin CustomBehavior
//~ End CustomBehavior

#undef LOCTEXT_NAMESPACE

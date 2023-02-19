// Scientific Ways

#include "MappingDetails.h"

#define LOCTEXT_NAMESPACE "MappingDetails"

TSharedRef<IDetailCustomization> FMappingDetails::MakeInstance()
{
	return MakeShareable(new FMappingDetails);
}

void FMappingDetails::CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder)
{
	AddStaticMeshCategory(InDetailBuilder);

	AddMappingBaseCategory(InDetailBuilder);
	
	AddMappingCategory(InDetailBuilder);
}

void FMappingDetails::AddStaticMeshCategory(IDetailLayoutBuilder& InDetailBuilder)
{
	IDetailCategoryBuilder& CustomCategoryBuilder = InDetailBuilder.EditCategory("Static Mesh");

	CustomCategoryBuilder.SetSortOrder(0);
}

void FMappingDetails::AddMappingBaseCategory(IDetailLayoutBuilder& InDetailBuilder)
{
	IDetailCategoryBuilder& BaseCategoryBuilder = InDetailBuilder.EditCategory("Common");

	BaseCategoryBuilder.SetSortOrder(1);
}

void FMappingDetails::AddMappingCategory(IDetailLayoutBuilder& InDetailBuilder)
{
	IDetailCategoryBuilder& CustomCategoryBuilder = InDetailBuilder.EditCategory("Properties");

	CustomCategoryBuilder.SetSortOrder(2);
}

#undef LOCTEXT_NAMESPACE

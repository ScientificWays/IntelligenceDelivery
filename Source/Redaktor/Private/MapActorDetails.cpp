// Scientific Ways

#include "MapActorDetails.h"

#define LOCTEXT_NAMESPACE "MapActorDetails"

TSharedRef<IDetailCustomization> FMapActorDetails::MakeInstance()
{
	return MakeShareable(new FMapActorDetails);
}

void FMapActorDetails::CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder)
{
	AddStaticMeshCategory(InDetailBuilder);

	AddMapActorBaseCategory(InDetailBuilder);
	
	AddMapActorCategory(InDetailBuilder);
}

void FMapActorDetails::AddStaticMeshCategory(IDetailLayoutBuilder& InDetailBuilder)
{
	IDetailCategoryBuilder& CustomCategoryBuilder = InDetailBuilder.EditCategory("Static Mesh");

	CustomCategoryBuilder.SetSortOrder(0);
}

void FMapActorDetails::AddMapActorBaseCategory(IDetailLayoutBuilder& InDetailBuilder)
{
	IDetailCategoryBuilder& BaseCategoryBuilder = InDetailBuilder.EditCategory("MapActorBase");

	BaseCategoryBuilder.SetSortOrder(1);
}

void FMapActorDetails::AddMapActorCategory(IDetailLayoutBuilder& InDetailBuilder)
{
	IDetailCategoryBuilder& CustomCategoryBuilder = InDetailBuilder.EditCategory("MapActor");

	CustomCategoryBuilder.SetSortOrder(2);
}

#undef LOCTEXT_NAMESPACE

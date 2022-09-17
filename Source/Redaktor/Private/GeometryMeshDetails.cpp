// Scientific Ways

#include "GeometryMeshDetails.h"

#define LOCTEXT_NAMESPACE "MapActorDetails"

TSharedRef<IDetailCustomization> FGeometryMeshDetails::MakeInstance()
{
	return MakeShareable(new FGeometryMeshDetails);
}

//~ Begin Customize
void FGeometryMeshDetails::CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder) // IDetailCustomization
{
	// TransformCommon
	{
		IDetailCategoryBuilder& TransformCommonCategoryBuilder = InDetailBuilder.EditCategory("TransformCommon");

		TransformCommonCategoryBuilder.AddProperty(TEXT("SplineParams"));

		TransformCommonCategoryBuilder.SetSortOrder(0);
	}
	// Materials
	{
		IDetailCategoryBuilder& MaterialsCategoryBuilder = InDetailBuilder.EditCategory("Materials");

		MaterialsCategoryBuilder.SetSortOrder(1);
	}
}
//~ End Customize

#undef LOCTEXT_NAMESPACE

// Scientific Ways

#include "Mapping/Construction/GeometryMeshComponent_Spline.h"

#include "Framework/FrameworkFunctionLibrary.h"

#include "Mapping/Construction/GeometryMesh_Spline.h"

UGeometryMeshComponent_Spline::UGeometryMeshComponent_Spline()
{
#if WITH_EDITORONLY_DATA
	MaterialData = FDefaultGeometryMaterialData::Initial;

	bFixDynamicMaterialInstanceOnMapCheck = true;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Iniaitlize
void UGeometryMeshComponent_Spline::OnRegister() // UActorComponent
{
	Super::OnRegister();

#if WITH_EDITOR
	ResetStartPos();

	UFrameworkFunctionLibrary::GetOrInitMaterialDataFromStaticMesh(MaterialData, this);
#endif // WITH_EDITOR
}
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
void UGeometryMeshComponent_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& MemberPropertyName = InPropertyChangedEvent.MemberProperty->GetFName();

		if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(FSplineMeshParams, StartPos))
		{
			ResetStartPos();
		}
		else if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(UGeometryMeshComponent_Spline, MaterialData))
		{
			UFrameworkFunctionLibrary::ApplyMaterialDataToStaticMesh(MaterialData, this);
		}
	}
}

void UGeometryMeshComponent_Spline::CheckForErrors() // UObject
{
	//UFrameworkFunctionLibrary::CheckStaticMeshFullOverlap(this);

	if (bFixDynamicMaterialInstanceOnMapCheck)
	{
		UFrameworkFunctionLibrary::TryFixStaticMeshDynamicMaterial(this);
	}
	Super::CheckForErrors();
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Mesh
bool UGeometryMeshComponent_Spline::SetStaticMesh(UStaticMesh* InStaticMesh) // UStaticMeshComponent
{


	return Super::SetStaticMesh(InStaticMesh);
}
//~ End Mesh

//~ Begin TransformCommon
#if WITH_EDITOR
void UGeometryMeshComponent_Spline::ResetStartPos()
{
	FVector LocationDelta = GetStartPosition();

	SetStartPosition(FVector::ZeroVector);

	SetEndPosition(GetEndPosition() - LocationDelta);

	AGeometryMesh_Spline* OwnerGeometryMesh = GetOwner<AGeometryMesh_Spline>();

	OwnerGeometryMesh->AddActorWorldOffset(LocationDelta);

	Modify();
}
#endif // WITH_EDITOR
//~ End TransformCommon

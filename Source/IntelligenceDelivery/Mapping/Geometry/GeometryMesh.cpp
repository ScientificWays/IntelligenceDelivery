// Scientific Ways

#include "Mapping/Geometry/GeometryMesh.h"

#include "Mapping/Geometry/GeometryMeshComponent.h"

#include "StaticMeshComponentLODInfo.h"

#define LOCTEXT_NAMESPACE "StaticMeshActor"

AGeometryMesh::AGeometryMesh(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UGeometryMeshComponent>(AStaticMeshActor::StaticMeshComponentName))
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Static;

	GeometryMeshComponent = Cast<UGeometryMeshComponent>(GetStaticMeshComponent());
	GeometryMeshComponent->SetupAttachment(RootComponent);
	{
		static ConstructorHelpers::FObjectFinderOptional<UStaticMesh> DefaultStaticMeshObject = ConstructorHelpers::FObjectFinderOptional<UStaticMesh>(TEXT("StaticMesh'/Game/Meshes/Geometry/SM_CubeSimple001a.SM_CubeSimple001a'"));
		GeometryMeshComponent->SetStaticMesh(DefaultStaticMeshObject.Get());
	}
	bCanBeInCluster = true;
}

//~ Begin Editor
#if WITH_EDITOR
void AGeometryMesh::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (ThisClass* OldGeometryMesh = Cast<ThisClass>(InOldActor))
	{
		GeometryMeshComponent->bOverrideLightMapRes = OldGeometryMesh->GeometryMeshComponent->bOverrideLightMapRes;
		GeometryMeshComponent->OverriddenLightMapRes = OldGeometryMesh->GeometryMeshComponent->OverriddenLightMapRes;
		GeometryMeshComponent->LightmapResolution = OldGeometryMesh->GeometryMeshComponent->LightmapResolution;
		GeometryMeshComponent->OriginOffset = OldGeometryMesh->GeometryMeshComponent->OriginOffset;
		GeometryMeshComponent->MaterialData = OldGeometryMesh->GeometryMeshComponent->MaterialData;
		GeometryMeshComponent->bFixDynamicMaterialInstanceOnMapCheck = OldGeometryMesh->GeometryMeshComponent->bFixDynamicMaterialInstanceOnMapCheck;

		GeometryMeshComponent->SetStaticMesh(OldGeometryMesh->GeometryMeshComponent->GetStaticMesh());
	}
}

void AGeometryMesh::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	if (InPropertyChangedEvent.Property)
	{
		const FName& MemberPropertyName = InPropertyChangedEvent.MemberProperty->GetFName();

		
	}
	Super::PostEditChangeProperty(InPropertyChangedEvent);
}

void AGeometryMesh::CheckForErrors() // UObject
{
	AActor::CheckForErrors();

	// Code duplicate of AStaticMeshActor::CheckForErrors() with removed same location check
	FMessageLog MapCheck("MapCheck");

	if (!GeometryMeshComponent)
	{
		FFormatNamedArguments Arguments;

		Arguments.Add(TEXT("ActorName"), FText::FromString(GetName()));

		MapCheck.Warning()
			->AddToken(FUObjectToken::Create(this))
			->AddToken(FTextToken::Create(FText::Format(LOCTEXT("MapCheck_Message_StaticMeshComponent", "Static mesh actor {ActorName} has NULL StaticMeshComponent property - please delete"), Arguments)))
			->AddToken(FMapErrorToken::Create(FMapErrors::StaticMeshComponent));
	}
	else if (GeometryMeshComponent->GetStaticMesh() != nullptr)
	{
		// If this mesh has overridden vertex colors, make sure that it matches up with the original mesh
		{
			int32 NumLODs = GeometryMeshComponent->GetStaticMesh()->GetNumLODs();

			for (int32 CurLODIndex = 0; CurLODIndex < NumLODs; ++CurLODIndex)
			{
				// Make sure the color vertex buffer's vertex count matches the rest of the mesh!
				const FStaticMeshLODResources& LODRenderData = GeometryMeshComponent->GetStaticMesh()->GetRenderData()->LODResources[CurLODIndex];

				// We may not have cached any LODData for this particular LODModel yet, so make sure that
				// we're in bounds before accessing the current model's LOD info
				if (GeometryMeshComponent->LODData.Num() > CurLODIndex)
				{
					const FStaticMeshComponentLODInfo& ComponentLODInfo = GeometryMeshComponent->LODData[CurLODIndex];

					if (ComponentLODInfo.OverrideVertexColors && ComponentLODInfo.OverrideVertexColors->GetNumVertices() != LODRenderData.GetNumVertices())
					{
						FFormatNamedArguments Arguments;

						Arguments.Add(TEXT("ActorName"), FText::FromString(GetName()));

						Arguments.Add(TEXT("LODIndex"), CurLODIndex);

						Arguments.Add(TEXT("StaticMeshName"), FText::FromString(GeometryMeshComponent->GetStaticMesh()->GetName()));

						// Uh oh, looks like the original mesh was changed since this instance's vertex
						// colors were painted down
						MapCheck.Warning()
							->AddToken(FUObjectToken::Create(this))
							->AddToken(FTextToken::Create(FText::Format(LOCTEXT("MapCheck_Message_VertexColorsNotMatchOriginalMesh", "{ActorName} (LOD {LODIndex}) has hand-painted vertex colors that no longer match the original StaticMesh ({StaticMeshName})"), Arguments)))
							->AddToken(FMapErrorToken::Create(FMapErrors::VertexColorsNotMatchOriginalMesh));
					}
				}
			}
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

#undef LOCTEXT_NAMESPACE

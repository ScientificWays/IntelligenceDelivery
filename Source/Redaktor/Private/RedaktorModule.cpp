// Scientific Ways

#include "RedaktorModule.h"

#include "IPlacementModeModule.h"

#include "PropertyEditorModule.h"

#include "GameplayDebugger.h"

#include "MapActorDetails.h"
#include "GeometryMeshDetails.h"
#include "GameplayDebuggerCategory_Delivery.h"

#include "Mapping/IDVolume.h"
#include "Mapping/IDLevelActor.h"

#define LOCTEXT_NAMESPACE "RedaktorModule"

/**
 * Implements the Redaktor module.
 */
class FRedaktorModuleImplementation : public FRedaktorModule
{

public:

	//~ Begin IModuleInterface Interface
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	virtual void StartupModule() override
	{
		FCoreDelegates::OnPostEngineInit.AddRaw(this, &FRedaktorModuleImplementation::OnPostEngineInit);

		FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));

		// IDLevelActor
		{
			PropertyModule.RegisterCustomClassLayout("IDLevelActor", FOnGetDetailCustomizationInstance::CreateStatic(&FMapActorDetails::MakeInstance));
			
			TSharedRef<FPropertySection> PropertySection = PropertyModule.FindOrCreateSection("IDLevelActor", "MapActor", LOCTEXT("MapActor", "Map Actor"));
			
			PropertySection->AddCategory("Map Actor Base");

			PropertySection->AddCategory("Map Actor");

			PropertySection->AddCategory("Static Mesh");
		}
		// IDVolume
		{
			PropertyModule.RegisterCustomClassLayout("IDVolume", FOnGetDetailCustomizationInstance::CreateStatic(&FMapActorDetails::MakeInstance));

			TSharedRef<FPropertySection> PropertySection = PropertyModule.FindOrCreateSection("IDVolume", "MapActor", LOCTEXT("MapActor", "Map Actor"));

			PropertySection->AddCategory("Map Actor Base");

			PropertySection->AddCategory("Map Actor");
		}
		// GeometryMesh
		{
			PropertyModule.RegisterCustomClassLayout("GeometryMesh", FOnGetDetailCustomizationInstance::CreateStatic(&FGeometryMeshDetails::MakeInstance));

			TSharedRef<FPropertySection> MeshSection = PropertyModule.FindOrCreateSection("GeometryMesh", "GeometryMesh", LOCTEXT("GeometryMesh", "Geometry Mesh"));

			TSharedRef<FPropertySection> MaterialsSection = PropertyModule.FindOrCreateSection("GeometryMesh", "GeometryMaterials", LOCTEXT("GeometryMaterials", "Geometry Materials"));

			MeshSection->AddCategory("TransformCommon");

			MeshSection->AddCategory("Static Mesh");

			MaterialsSection->AddCategory("Materials");
		}
		// GeometryMesh_Spline
		{
			PropertyModule.RegisterCustomClassLayout("GeometryMesh_Spline", FOnGetDetailCustomizationInstance::CreateStatic(&FGeometryMeshDetails::MakeInstance));

			TSharedRef<FPropertySection> MeshSection = PropertyModule.FindOrCreateSection("GeometryMesh_Spline", "GeometryMesh", LOCTEXT("GeometryMesh", "Geometry Mesh"));

			TSharedRef<FPropertySection> MaterialsSection = PropertyModule.FindOrCreateSection("GeometryMesh_Spline", "GeometryMaterials", LOCTEXT("GeometryMaterials", "Geometry Materials"));

			MeshSection->AddCategory("TransformCommon");

			MeshSection->AddCategory("SplineMesh");

			MeshSection->AddCategory("Static Mesh");

			MaterialsSection->AddCategory("Materials");
		}
#if WITH_GAMEPLAY_DEBUGGER

		//If the gameplay debugger is available, register the category and notify the editor about the changes
		IGameplayDebugger& GameplayDebuggerModule = IGameplayDebugger::Get();

		GameplayDebuggerModule.RegisterCategory("Delivery", IGameplayDebugger::FOnGetCategory::CreateStatic(&FGameplayDebuggerCategory_Delivery::MakeInstance), EGameplayDebuggerCategoryState::Disabled);

		GameplayDebuggerModule.NotifyCategoriesChanged();
#endif
	}
	// This function may be called during shutdown to clean up your module. For modules that support dynamic reloading,
	// we call this function before unloading the module.
	virtual void ShutdownModule() override
	{
		FGlobalTabmanager::Get()->UnregisterNomadTabSpawner("MapActorEditor");

		FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));

		PropertyModule.UnregisterCustomClassLayout("IDLevelActor");

		PropertyModule.UnregisterCustomClassLayout("IDVolume");

		PropertyModule.UnregisterCustomClassLayout("GeometryMesh");

		PropertyModule.UnregisterCustomClassLayout("GeometryMesh_Spline");

		if (IPlacementModeModule* PlacementModeModulePtr = FModuleManager::GetModulePtr<IPlacementModeModule>(TEXT("PlacementMode")))
		{
			PlacementModeModulePtr->UnregisterPlacementCategory(FRedaktorPlacementCategories::MapActors());

			PlacementModeModulePtr->OnPlacementModeCategoryRefreshed().Remove(PlacementModeCategoryRefreshHandle);
		}
#if WITH_GAMEPLAY_DEBUGGER
		//If the gameplay debugger is available, unregister the category
		if (IGameplayDebugger::IsAvailable())
		{
			IGameplayDebugger& GameplayDebuggerModule = IGameplayDebugger::Get();

			GameplayDebuggerModule.UnregisterCategory("Delivery");
		}
#endif
	}
	//~ End IModuleInterface Interface

	void OnPostEngineInit()
	{
		IPlacementModeModule& PlacementModeModule = FModuleManager::GetModuleChecked<IPlacementModeModule>(TEXT("PlacementMode"));

		// MapActor placement category
		{
			int32 SortOrder = 0;

			PlacementModeModule.RegisterPlacementCategory
			(
				FPlacementCategoryInfo
				(
					NSLOCTEXT("PlacementMode", "MapActors", "Map Actors"),
					FSlateIcon(FAppStyle::GetAppStyleSetName(), "PlacementBrowser.Icons.MapActors"),
					FRedaktorPlacementCategories::MapActors(),
					TEXT("PMMapActors"),
					0
				)
			);
			PlacementModeCategoryRefreshHandle = PlacementModeModule.OnPlacementModeCategoryRefreshed().AddRaw(this, &FRedaktorModuleImplementation::RegenerateItemsForCategory);
		}
	}
private:

	void RegenerateItemsForCategory(FName InCategory)
	{
		if (InCategory == FRedaktorPlacementCategories::MapActors())
		{
			RefreshMapActorsCategory();
		}
	}

	void RefreshMapActorsCategory()
	{
		IPlacementModeModule& PlacementModeModule = FModuleManager::GetModuleChecked<IPlacementModeModule>(TEXT("PlacementMode"));

		for (const FPlacementModeID& SampleItemID : MapActorsCategoryItemIDs)
		{
			PlacementModeModule.UnregisterPlaceableItem(SampleItemID);
		}
		MapActorsCategoryItemIDs.Empty();

		// Add loaded classes
		for (TObjectIterator<UClass> ClassIterator; ClassIterator; ++ClassIterator)
		{
			const UClass* SampleClass = *ClassIterator;

			if (!SampleClass->HasAllClassFlags(CLASS_NotPlaceable) &&
				!SampleClass->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists) &&
				(SampleClass->IsChildOf(AIDLevelActor::StaticClass()) || SampleClass->IsChildOf(AIDVolume::StaticClass())) &&
				SampleClass->ClassGeneratedBy == nullptr)
			{
				UActorFactory* Factory = GEditor->FindActorFactoryByClassForActorClass(UActorFactory::StaticClass(), SampleClass);

				TOptional<FPlacementModeID> RegisteredItemID = PlacementModeModule.RegisterPlaceableItem
				(
					FRedaktorPlacementCategories::MapActors(),
					MakeShareable(new FPlaceableItem(Factory, FAssetData(SampleClass)))
				);
				if (RegisteredItemID.IsSet())
				{
					MapActorsCategoryItemIDs.Add(RegisteredItemID.GetValue());
				}
			}
		}
	}
	TArray<FPlacementModeID> MapActorsCategoryItemIDs;

	FDelegateHandle PlacementModeCategoryRefreshHandle;
};

IMPLEMENT_MODULE(FRedaktorModuleImplementation, RedaktorEditorMode)

#undef LOCTEXT_NAMESPACE

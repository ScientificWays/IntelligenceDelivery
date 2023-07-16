// Scientific Ways

#include "RedaktorModule.h"

#include "IPlacementModeModule.h"

#include "PropertyEditorModule.h"

#include "GameplayDebugger.h"

#include "MappingDetails.h"
#include "GeometryMeshDetails.h"
#include "GameplayDebuggerCategory_Delivery.h"

#include "Mapping/Volumes/IDTriggerVolume_Base.h"
#include "Mapping/MappingActor_Base.h"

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

		// MappingActor_Base
		{
			PropertyModule.RegisterCustomClassLayout("MappingActor_Base", FOnGetDetailCustomizationInstance::CreateStatic(&FMappingDetails::MakeInstance));
			
			TSharedRef<FPropertySection> MappingSection = PropertyModule.FindOrCreateSection("MappingActor_Base", "Mapping", LOCTEXT("Mapping", "Mapping"));

			MappingSection->AddCategory("Common");
			MappingSection->AddCategory("Properties");
			MappingSection->AddCategory("Static Mesh");
		}
		// IDTriggerVolume_Base
		{
			PropertyModule.RegisterCustomClassLayout("IDTriggerVolume_Base", FOnGetDetailCustomizationInstance::CreateStatic(&FMappingDetails::MakeInstance));

			TSharedRef<FPropertySection> MappingSection = PropertyModule.FindOrCreateSection("IDTriggerVolume_Base", "Mapping", LOCTEXT("Mapping", "Mapping"));

			MappingSection->AddCategory("Common");
			MappingSection->AddCategory("Trigger");
			MappingSection->AddCategory("Properties");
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
		FGlobalTabmanager::Get()->UnregisterNomadTabSpawner("MappingEditor");

		FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));

		PropertyModule.UnregisterCustomClassLayout("MappingActor_Base");

		PropertyModule.UnregisterCustomClassLayout("IDTriggerVolume_Base");

		PropertyModule.UnregisterCustomClassLayout("GeometryMesh");

		PropertyModule.UnregisterCustomClassLayout("GeometryMesh_Spline");

		if (IPlacementModeModule* PlacementModeModulePtr = FModuleManager::GetModulePtr<IPlacementModeModule>(TEXT("PlacementMode")))
		{
			PlacementModeModulePtr->UnregisterPlacementCategory(FRedaktorPlacementCategories::Mapping());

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

		// Mapping placement category
		{
			int32 SortOrder = 0;

			PlacementModeModule.RegisterPlacementCategory
			(
				FPlacementCategoryInfo
				(
					NSLOCTEXT("PlacementMode", "Mapping", "Mapping"),
					FSlateIcon(FAppStyle::GetAppStyleSetName(), "PlacementBrowser.Icons.Mapping"),
					FRedaktorPlacementCategories::Mapping(),
					TEXT("PMMapping"),
					0
				)
			);
			PlacementModeCategoryRefreshHandle = PlacementModeModule.OnPlacementModeCategoryRefreshed().AddRaw(this, &FRedaktorModuleImplementation::RegenerateItemsForCategory);
		}
	}
private:

	void RegenerateItemsForCategory(FName InCategory)
	{
		if (InCategory == FRedaktorPlacementCategories::Mapping())
		{
			RefreshMappingCategory();
		}
	}

	void RefreshMappingCategory()
	{
		IPlacementModeModule& PlacementModeModule = FModuleManager::GetModuleChecked<IPlacementModeModule>(TEXT("PlacementMode"));

		for (const FPlacementModeID& SampleItemID : MappingCategoryItemIDs)
		{
			PlacementModeModule.UnregisterPlaceableItem(SampleItemID);
		}
		MappingCategoryItemIDs.Empty();

		// Add loaded classes
		for (TObjectIterator<UClass> ClassIterator; ClassIterator; ++ClassIterator)
		{
			const UClass* SampleClass = *ClassIterator;

			if (!SampleClass->HasAllClassFlags(CLASS_NotPlaceable) &&
				!SampleClass->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists) &&
				(SampleClass->IsChildOf(AMappingActor_Base::StaticClass()) || SampleClass->IsChildOf(AIDTriggerVolume_Base::StaticClass())) &&
				SampleClass->ClassGeneratedBy == nullptr)
			{
				UActorFactory* Factory = GEditor->FindActorFactoryByClassForActorClass(UActorFactory::StaticClass(), SampleClass);

				TOptional<FPlacementModeID> RegisteredItemID = PlacementModeModule.RegisterPlaceableItem
				(
					FRedaktorPlacementCategories::Mapping(),
					MakeShareable(new FPlaceableItem(Factory, FAssetData(SampleClass)))
				);
				if (RegisteredItemID.IsSet())
				{
					MappingCategoryItemIDs.Add(RegisteredItemID.GetValue());
				}
			}
		}
	}
	TArray<FPlacementModeID> MappingCategoryItemIDs;

	FDelegateHandle PlacementModeCategoryRefreshHandle;
};

IMPLEMENT_MODULE(FRedaktorModuleImplementation, RedaktorEditorMode)

#undef LOCTEXT_NAMESPACE

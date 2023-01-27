// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_GetNearestRelevantItem.h"

#include "Framework/IDGameState.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Interfaces/CharacterInterface.h"

UBTS_GetNearestRelevantItem::UBTS_GetNearestRelevantItem()
{
	NodeName = TEXT("Get nearest relevant item");
}

void UBTS_GetNearestRelevantItem::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboard = OwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (TScriptInterface<ICharacterInterface> OwnerCharacterInterface = OwnerPawn)
				{
					FVector OwnerPawnLocation = OwnerPawn->GetActorLocation();

					bool bNeedPrimary = false;

					bool bNeedSecondary = false;

					bool bNeedThrowable = false;

					bool bNeedConsumable = false;

					UIDASC_Character* ASC = OwnerCharacterInterface->GetASC();

					const FInventoryData& OwnerInventoryData = ASC->GetInventoryData();

					if (!OwnerInventoryData.SlotArray[0].ItemCache.ItemData)
					{
						bNeedPrimary = true;
					}
					if (!OwnerInventoryData.SlotArray[1].ItemCache.ItemData)
					{
						bNeedSecondary = true;
					}
					if (!OwnerInventoryData.SlotArray[2].ItemCache.ItemData)
					{
						bNeedThrowable = true;
					}
					if (!OwnerInventoryData.SlotArray[3].ItemCache.ItemData)
					{
						bNeedConsumable = true;
					}
					AActor* OutNearestRelevantItem = nullptr;

					if (bNeedPrimary || bNeedSecondary || bNeedThrowable || bNeedConsumable)
					{
						AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();

						check(IDGameState);

						const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;

						TArray<AActor*> FoundItemArray;

						TArray<AActor*> IgnoreActorArray;

						TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypeArray;

						ObjectTypeArray.Add(ObjectTypeQuery_PhysicsBody);

						UKismetSystemLibrary::SphereOverlapActors(GetWorld(), OwnerPawn->GetActorLocation(), SearchRadius, ObjectTypeArray, AIDItem::StaticClass(), IgnoreActorArray, FoundItemArray);

						ESlotType CurrSlotType;

						float CurrSquaredDistance = NULL;

						float MinSquaredDistance = MAX_FLT;

						for (AActor* ItemActor : FoundItemArray)
						{
							CurrSquaredDistance = (OwnerPawnLocation - ItemActor->GetActorLocation()).SizeSquared();

							const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(Cast<AIDItem>(ItemActor)->GetItem().ItemName, FString());

							check(ItemData);

							CurrSlotType = ItemData->SlotType;

							if ((bNeedPrimary	&& CurrSlotType == ESlotType::Primary)
							|| (bNeedSecondary	&& CurrSlotType == ESlotType::Secondary) 
							|| (bNeedThrowable	&& CurrSlotType == ESlotType::Throwable)
							|| (bNeedConsumable	&& CurrSlotType == ESlotType::Consumable))
							{
								if (CurrSquaredDistance < MinSquaredDistance)
								{
									MinSquaredDistance = CurrSquaredDistance;

									OutNearestRelevantItem = ItemActor;
								}
							}
						}
					}
					OwnerBlackboard->SetValueAsObject(OutItemActorKey.SelectedKeyName, OutNearestRelevantItem);
				}
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}

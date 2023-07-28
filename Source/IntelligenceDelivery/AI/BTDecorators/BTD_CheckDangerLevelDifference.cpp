// Scientific Ways

#include "AI/BTDecorators/BTD_CheckDangerLevelDifference.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

UBTD_CheckDangerLevelDifference::UBTD_CheckDangerLevelDifference()
{
	NodeName = TEXT("Check danger level difference");

	InEnemyActorKey.AllowNoneAsValue(true);
}

bool UBTD_CheckDangerLevelDifference::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (AIDCharacter_Base* OwnerCharacterBase = Cast<AIDCharacter_Base>(OwnerController->GetPawn()))
		{
			if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
			{
				if (AIDCharacter_Base* EnemyCharacterBase = Cast<AIDCharacter_Base>(OwnerBlackboardComponent->GetValueAsObject(InEnemyActorKey.SelectedKeyName)))
				{
					uint8 OwnerDangerLevel = static_cast<uint8>(OwnerCharacterBase->GetDangerLevel());

					uint8 EnemyDangerLevel = static_cast<uint8>(EnemyCharacterBase->GetDangerLevel());

					int8 DangerLevelDifference = OwnerDangerLevel - EnemyDangerLevel;

					if (DangerLevelDifference < 0 && SelectedDiifferenceType == EDiifferenceType::Negative)
					{
						return true;
					}
					else if (DangerLevelDifference == 0 && SelectedDiifferenceType == EDiifferenceType::Zero)
					{
						return true;
					}
					else if (DangerLevelDifference > 0 && SelectedDiifferenceType == EDiifferenceType::Positive)
					{
						return true;
					}
				}
			}
		}
	}
	return false;
}

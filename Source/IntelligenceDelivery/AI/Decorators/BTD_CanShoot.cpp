// Scientific Ways

#include "AI/Decorators/BTD_CanShoot.h"

#include "AI/IDAIController.h"

UBTD_CanShoot::UBTD_CanShoot()
{
	NodeName = TEXT("Can shoot");


}

bool UBTD_CanShoot::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				return /*OwnerController->CanShoot()*/true;
			}
		}
	}
	return false;
}

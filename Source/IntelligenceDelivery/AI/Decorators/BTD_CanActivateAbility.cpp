// Scientific Ways

#include "AI/Decorators/BTD_CanActivateAbility.h"

//#include "GAS/IDASC_Base.h"

UBTD_CanActivateAbility::UBTD_CanActivateAbility()
{
	NodeName = TEXT("Can activate ability");

	//bNotifyBecomeRelevant = true;

	AbilityClassKey.AllowNoneAsValue(true);
	AbilityClassKey.AddClassFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, AbilityClassKey), UGameplayAbility::StaticClass());

	//bTryCacheAbilityOnBecomeRelevant = true;
}

//~ Begin Decorator
/*uint16 UBTD_CanActivateAbility::GetInstanceMemorySize() const // UBTNode
{
	return sizeof(FThisTaskMemory);
}*/

FString UBTD_CanActivateAbility::GetStaticDescription() const // UBTNode
{
	FString AbilityData = TEXT("from ");

	if (AbilityClassKey.IsSet())
	{
		AbilityData += (AbilityClassKey.SelectedKeyName.ToString() + TEXT(" input"));
	}
	else
	{
		static const UEnum* AbilityInputEnum = StaticEnum<EIDAbilityInputID>();
		AbilityData += AbilityInputEnum->GetNameStringByIndex(static_cast<int32>(InputID));
	}
	return FString::Printf(TEXT("%s: %s"), *Super::GetStaticDescription(), *AbilityData);
}

/*void UBTD_CanActivateAbility::OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTAuxiliaryNode
{
	Super::OnBecomeRelevant(InOwnerTree, InNodeMemory);

	if (bTryCacheAbilityOnBecomeRelevant)
	{
		if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
		{
			if (UAbilitySystemComponent* OwnerASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerController->GetPawn()))
			{
				FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
				ThisNodeMemory->AbilitySpec = TryGetAbilitySpec(InOwnerTree, OwnerASC);
			}
		}
	}
}*/

bool UBTD_CanActivateAbility::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UAbilitySystemComponent* OwnerASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerController->GetPawn()))
		{
			/*FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
			check(ThisNodeMemory);
			
			if (FGameplayAbilitySpec* AbilitySpec = ThisNodeMemory->AbilitySpec ? ThisNodeMemory->AbilitySpec : TryGetAbilitySpec(InOwnerTree, OwnerASC))
			{
				return AbilitySpec->Ability->CanActivateAbility(AbilitySpec->Handle, OwnerASC->AbilityActorInfo.Get());
			}*/
			if (const FGameplayAbilitySpec* AbilitySpec = TryGetAbilitySpec(InOwnerTree, OwnerASC))
			{
				return AbilitySpec->Ability->CanActivateAbility(AbilitySpec->Handle, OwnerASC->AbilityActorInfo.Get());
			}
		}
	}
	return false;
}

FGameplayAbilitySpec* UBTD_CanActivateAbility::TryGetAbilitySpec(const UBehaviorTreeComponent& InOwnerTree, const UAbilitySystemComponent* FromASC) const
{
	if (const UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
	{
		if (AbilityClassKey.IsSet())
		{
			return FromASC->FindAbilitySpecFromClass(BlackboardComponent->GetValueAsClass(AbilityClassKey.SelectedKeyName));
		}
		else
		{
			return FromASC->FindAbilitySpecFromInputID(static_cast<int32>(InputID));
		}
	}
	return nullptr;
}
//~ End Decorator

// Scientific Ways

#include "AI/IDAIPerceptionComponent.h"

//#include "Gameplay/Characters/InterceptorCharacter.h"

//#include "GAS/IDASC_Character.h"
//#include "GAS/IDGameplayTags.h"

UIDAIPerceptionComponent::UIDAIPerceptionComponent()
{
	UAISenseConfig_Sight* SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config"));
	SensesConfig.Add(SightConfig);

	SightConfig->SightRadius = 6000.0f;
	SightConfig->LoseSightRadius = 6100.0f;
	SightConfig->PeripheralVisionAngleDegrees = 90.0f;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = false;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
	SightConfig->AutoSuccessRangeFromLastSeenLocation = -1.0f;
	SightConfig->PointOfViewBackwardOffset = 50.0f;
	SightConfig->NearClippingRadius = 50.0f;
	SightConfig->SetMaxAge(5.0f);

	DominantSense = *SightConfig->GetSenseImplementation();

	UAISenseConfig_Hearing* HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing Config"));
	SensesConfig.Add(HearingConfig);

	HearingConfig->HearingRange = 10000.f;
	HearingConfig->SetMaxAge(5.0f);

	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = false;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = false;

	UAISenseConfig_Damage* DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("Damage Config"));
	SensesConfig.Add(DamageConfig);

	DamageConfig->SetMaxAge(5.0f);
}

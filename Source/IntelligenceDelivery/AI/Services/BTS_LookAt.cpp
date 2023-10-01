// Scientific Ways

#include "AI/Services/BTS_LookAt.h"

#include "AI/Tasks/BTT_LookAt.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

UBTS_LookAt::UBTS_LookAt()
{
	NodeName = TEXT("Look At");

	BlackboardKey.AllowNoneAsValue(true);
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey));
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());

	FocusPriority = EIDAIFocusPriority::Gameplay;
	bClearAllFocuses = false;
	Offset = FRotator::ZeroRotator;
	bLookAtPawnViewLocation = true;

#if WITH_EDITORONLY_DATA
	bDrawDebug = false;
#endif // WITH_EDITORONLY_DATA 
}

//~ Begin Service
void UBTS_LookAt::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
#if WITH_EDITORONLY_DATA
	UBTT_LookAt::Common_SetFocalPoint(*this, InOwnerTree, InNodeMemory, BlackboardKey, FocusPriority, bClearAllFocuses, Offset, bLookAtPawnViewLocation, bDrawDebug);
#else
	UBTT_LookAt::Common_SetFocalPoint(*this, InOwnerTree, InNodeMemory, BlackboardKey, FocusPriority, bClearAllFocuses, Offset, bLookAtPawnViewLocation);
#endif // WITH_EDITORONLY_DATA
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
//~ End Service

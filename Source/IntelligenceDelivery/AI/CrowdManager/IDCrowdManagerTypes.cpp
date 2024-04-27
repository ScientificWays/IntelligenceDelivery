// Scientific Ways

#include "IDCrowdManagerTypes.h"

#include "IDCrowdManager.h"

#include "AI/Tactics/TacticSettingTypes.h"

#include "AI/Tactics/IDTactic.h"

#include "Interfaces/CenterActorInterface.h"

void FTacticTask::StartExecution()
{
	if (!bExecutionStarted)
	{
		bExecutionStarted = true;

		ExecutionStartTime = Executor->GetWorld()->GetTimeSeconds();
	}
}

bool FTacticTask::IsInfinite()
{
	switch (GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehavior: return true; break;

		case EGroupTacticActionType::StayInRadius: return true; break;

		case EGroupTacticActionType::Relocation: return false; break;

		default: break;
	}
	return true;
}

bool FTacticTask::CanBeCompletedNow()
{
	switch (GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehavior:
		{
			return Executor->GetWorld()->GetTimeSeconds() - ExecutionStartTime > MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::StayInRadius:
		{
			return Executor->GetWorld()->GetTimeSeconds() - ExecutionStartTime > MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::Relocation:
		{
			return IsCompleted();
		}
		default: break;
	}
	return true;
}

bool FTacticTask::IsCompleted()
{
	switch (GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehavior: return false; break;

		case EGroupTacticActionType::StayInRadius: return false; break;

		case EGroupTacticActionType::Relocation:
		{
			if (TargetCenterType == ETargetCenterType::AIGridPoint || TargetCenterType == ETargetCenterType::FollowerExecutionStartLocation)
			{
				return (Executor->GetActorLocation() - TargetCenterLocation).SizeSquared() < FMath::Square(RequiredRadius);
			}
			else if (TargetCenterType == ETargetCenterType::CenterActor)
			{
				return (Executor->GetActorLocation() - CenterActor->GetActorLocation()).SizeSquared() < FMath::Square(RequiredRadius);
			}
		}
		default: break;
	}
	return true;
}

int32 FTacticProcessData::AddTacticStepIndex(int32 InNumber/* = 1*/)
{
	int32 TacticStepsNum = Vertex->GetTacticStepsNum();

	if (InNumber > 0)
	{
		LoopIndex += InNumber / TacticStepsNum;
	}
	int32 NewIndex = TacticStepIndex + InNumber % TacticStepsNum;

	if (NewIndex < 0)
	{
		NewIndex = TacticStepsNum - NewIndex;
	}
	else if (TacticStepsNum < NewIndex)
	{
		NewIndex = NewIndex - TacticStepsNum;
	}
	return TacticStepIndex = NewIndex;
}

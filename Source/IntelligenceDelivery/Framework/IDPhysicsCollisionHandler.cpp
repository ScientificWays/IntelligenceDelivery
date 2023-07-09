// Scientific Ways

#include "Framework/IDPhysicsCollisionHandler.h"

#include "Framework/IDGameState.h"

UIDPhysicsCollisionHandler::UIDPhysicsCollisionHandler()
{
	ImpactVelocityThreshold = 400.0f;
	AngularImpactVelocityThreshold = 400.0f;
}

//~ Begin Initialize
void UIDPhysicsCollisionHandler::InitCollisionHandler() // UPhysicsCollisionHandler
{
	Super::InitCollisionHandler();

	IDGameState = GetWorld()->GetGameState<AIDGameState>();

	//check(IDGameState);
}
//~ End Initialize

//~ Begin Notifies
void UIDPhysicsCollisionHandler::HandlePhysicsCollisions_AssumesLocked(TArray<FCollisionNotifyInfo>& InPendingCollisionNotifies) // UPhysicsCollisionHandler
{
	const float TimeSinceLastImpact = GetWorld()->GetTimeSeconds() - LastImpactSoundTime;

	if (TimeSinceLastImpact < ImpactReFireDelay)
	{
		return;
	}
	for (const FCollisionNotifyInfo& SampleNotifyInfo : InPendingCollisionNotifies)
	{
		if (SampleNotifyInfo.IsValidForNotify() && SampleNotifyInfo.RigidCollisionData.ContactInfos.Num() > 0)
		{
			HandleSingleImpact(SampleNotifyInfo.Info0, SampleNotifyInfo.Info1, SampleNotifyInfo.RigidCollisionData);
		}
	}
}
//~ End Notifies

//~ Begin Impact
void UIDPhysicsCollisionHandler::HandleSingleImpact(const FRigidBodyCollisionInfo& InInfo0, const FRigidBodyCollisionInfo& InInfo1, const FCollisionImpactData& InImpactData)
{
	FRigidBodyContactInfo ContactInfo = InImpactData.ContactInfos[0];

	FBodyInstance* BodyInstance0 = InInfo0.GetBodyInstance();
	FBodyInstance* BodyInstance1 = InInfo1.GetBodyInstance();

	if (BodyInstance0 && BodyInstance1)
	{
		const FPhysicsActorHandle Handle0 = BodyInstance0->GetPhysicsActorHandle();
		const FPhysicsActorHandle Handle1 = BodyInstance1->GetPhysicsActorHandle();

		if (!FPhysicsInterface::IsValid(Handle0) || !FPhysicsInterface::IsValid(Handle1))
		{
			/*const UPrimitiveComponent* PrimitiveComponent0 = BodyInstance0->OwnerComponent.Get();
			const UPrimitiveComponent* PrimitiveComponent1 = BodyInstance1->OwnerComponent.Get();

			if (PrimitiveComponent0 && PrimitiveComponent1)
			{
				UE_LOG(LogChaos, Warning, TEXT("Collision handler encountered invalid actor\n\t%s:%s [%s] - %s\n\t%s:%s [%s] - %s"),
					*PrimitiveComponent0->GetOwner()->GetName(), *PrimitiveComponent0->GetName(), *PrimitiveComponent0->GetClass()->GetName(), FPhysicsInterface::IsValid(Handle0) ? TEXT("Valid") : TEXT("Invalid"),
					*PrimitiveComponent1->GetOwner()->GetName(), *PrimitiveComponent1->GetName(), *PrimitiveComponent1->GetClass()->GetName(), FPhysicsInterface::IsValid(Handle1) ? TEXT("Valid") : TEXT("Invalid"));
			}
			else
			{
				UE_LOG(LogChaos, Warning, TEXT("Collision handler encountered invalid actors and could not recover components"));
			}*/
			return;
		}
		FVector Velocity0 = BodyInstance0->GetUnrealWorldVelocityAtPoint_AssumesLocked(ContactInfo.ContactPosition);
		FVector AngularVelocity0 = FMath::RadiansToDegrees(BodyInstance0->GetUnrealWorldAngularVelocityInRadians_AssumesLocked());

		FVector Velocity1 = BodyInstance1->GetUnrealWorldVelocityAtPoint_AssumesLocked(ContactInfo.ContactPosition);
		FVector AngularVelocity1 = FMath::RadiansToDegrees(BodyInstance1->GetUnrealWorldAngularVelocityInRadians_AssumesLocked());

		float ImpactVelocity = FMath::Abs((Velocity1 - Velocity0) | ContactInfo.ContactNormal) * 0.3f;
		float AngularVelocity = (AngularVelocity1 - AngularVelocity0).Size() * 5.0f;

		//UE_LOG(LogServer, Log, TEXT("Velocity1 = %f %f %f, Velocity0 = %f %f %f, ImpactVelocity = %f"), Velocity1.X, Velocity1.Y, Velocity1.Z, Velocity0.X, Velocity0.Y, Velocity0.Z, AngularVelocity);
		//UE_LOG(LogServer, Log, TEXT("AngularVelocity11 = %f %f %f, AngularVelocity0 = %f %f %f, AngularVelocity = %f"), AngularVelocity1.X, AngularVelocity1.Y, AngularVelocity1.Z, AngularVelocity0.X, AngularVelocity0.Y, AngularVelocity0.Z, AngularVelocity);

		if (UWorld* World = GetWorld())
		{
			EPhysicalSurface ImpactSurface = UPhysicalMaterial::DetermineSurfaceType(ContactInfo.PhysMaterial[0]);

			if (ImpactVelocity > ImpactVelocityThreshold)
			{
				IDGameState->Local_CreatePhysicsImpactFX(ContactInfo.ContactPosition, ContactInfo.ContactNormal.ToOrientationRotator(), ImpactSurface, ImpactVelocity);
			}
			else if (AngularVelocity > AngularImpactVelocityThreshold)
			{
				IDGameState->Local_CreatePhysicsImpactFX(ContactInfo.ContactPosition, ContactInfo.ContactNormal.ToOrientationRotator(), ImpactSurface, AngularVelocity);
			}
			LastImpactSoundTime = World->GetTimeSeconds();
		}
	}
}
//~ End Impact

// Scientific Ways

#include "Gameplay/Characters/ThirdPersonMeshPivotComponent.h"

UThirdPersonMeshPivotComponent::UThirdPersonMeshPivotComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	//PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
	PrimaryComponentTick.TickGroup = ETickingGroup::TG_PostPhysics;

	bAutoActivate = true;

	bDelayedRotation = false;
	DelayedRotationStartAngle = 60.0f;
	DelayedRotationStopAngle = 5.0f;
	DelayedRotationStartVelocitySquared = 100.0f * 100.0f;
	DelayedRotationSpeed = 4.0f;
}

//~ Begin Editor
#if WITH_EDITOR
void UThirdPersonMeshPivotComponent::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, bDelayedRotation))
		{
			SetUsingDelayedRotation(bDelayedRotation);
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void UThirdPersonMeshPivotComponent::OnRegister() // UActorComponent
{
	Super::OnRegister();

	
}
//~ End Initialize

//~ Begin Update
void UThirdPersonMeshPivotComponent::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	RotationDeltaYaw = 0.0f;

	if (bDelayedRotation)
	{
		SetComponentTickEnabled(false);
		USceneComponent* RootComponent = GetOwner()->GetRootComponent();
		OwnerTransformUpdatedHandle = RootComponent->TransformUpdated.AddUObject(this, &UThirdPersonMeshPivotComponent::OnOwnerTransformChanged);
	}
}

void UThirdPersonMeshPivotComponent::TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction) // UActorComponent
{
	Super::TickComponent(InDeltaSeconds, InTickType, InThisTickFunction);
	RotationTick(InDeltaSeconds);
}

void UThirdPersonMeshPivotComponent::TryDisableComponentTick()
{
	if (bRotateToView == false && ForceUpdateRotationDeltaYawCounter == 0u)
	{
		if (FramesUntilDisableTick == 0u)
		{
			SetComponentTickEnabled(false);
			USceneComponent* RootComponent = GetOwner()->GetRootComponent();
			OwnerTransformUpdatedHandle = RootComponent->TransformUpdated.AddUObject(this, &UThirdPersonMeshPivotComponent::OnOwnerTransformChanged);
		}
		else
		{
			--FramesUntilDisableTick;
		}
	}
}

void UThirdPersonMeshPivotComponent::OnOwnerTransformChanged(USceneComponent* InUpdatedComponent, EUpdateTransformFlags InUpdateTransformFlags, ETeleportType InTeleportType)
{
	SetComponentTickEnabled(true);

	USceneComponent* RootComponent = GetOwner()->GetRootComponent();
	RootComponent->TransformUpdated.Remove(OwnerTransformUpdatedHandle);
	OwnerTransformUpdatedHandle.Reset();
	
	FramesUntilDisableTick = 10u;
}
//~ End Update

//~ Begin Target
void UThirdPersonMeshPivotComponent::SetTargetMeshComponent(USkeletalMeshComponent* InComponent)
{
	TargetMeshComponent = InComponent;
}

void UThirdPersonMeshPivotComponent::SetTargetCMC(UCharacterMovementComponent* InComponent)
{
	TargetCMC = InComponent;
}
//~ End Target

//~ Begin Rotation
void UThirdPersonMeshPivotComponent::SetUsingDelayedRotation(const bool bNewValue)
{
	bDelayedRotation = bNewValue;

	PrimaryComponentTick.bStartWithTickEnabled = bDelayedRotation;
	SetUsingAbsoluteRotation(bDelayedRotation);
}

void UThirdPersonMeshPivotComponent::RotationTick(float InDeltaSeconds)
{
	if (ForceUpdateRotationDeltaYawCounter || bDelayedRotation)
	{
		AActor* Owner = GetOwner();
		float ActorRotationYaw = Owner->GetActorRotation().Yaw;
		float MeshPivotRotationYaw = GetRelativeRotation().Yaw;

		RotationDeltaYaw = FRotator::NormalizeAxis(ActorRotationYaw - MeshPivotRotationYaw);
	}
	if (ForceDisableRotationCounter)
	{
		TryDisableComponentTick();
		return;
	}
	if (bRotateToView)
	{
		if (FMath::Abs(RotationDeltaYaw) > DelayedRotationStopAngle)
		{
			AActor* Owner = GetOwner();
			float ActorRotationYaw = Owner->GetActorRotation().Yaw;
			FRotator MeshPivotRotation = GetRelativeRotation();

			if (FMath::Abs(RotationDeltaYaw) > DelayedRotationStartAngle + 1.0f)
			{
				float NewPivotRotationYaw = ActorRotationYaw - (RotationDeltaYaw > 0.0f ? DelayedRotationStartAngle : -DelayedRotationStartAngle);
				MeshPivotRotation.Yaw = FRotator::NormalizeAxis(NewPivotRotationYaw);
			}
			else
			{
				MeshPivotRotation.Yaw += RotationDeltaYaw * DelayedRotationSpeed * InDeltaSeconds;
			}
			SetRelativeRotation(MeshPivotRotation);
			FramesUntilDisableTick = 10u;
		}
		else
		{
			bRotateToView = false;
			TryDisableComponentTick();
		}
	}
	else
	{
		if (TargetCMC && TargetCMC->Velocity.SizeSquared2D() > DelayedRotationStartVelocitySquared)
		{
			bRotateToView = true;
		}
		else if (FMath::Abs(RotationDeltaYaw) > DelayedRotationStartAngle)
		{
			bRotateToView = true;
		}
		else
		{
			TryDisableComponentTick();
		}
	}
}
//~ End Rotation

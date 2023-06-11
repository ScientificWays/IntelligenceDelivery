// Scientific Ways

#include "Animation/IDAnimNotify_MuzzleFlash.h"

UIDAnimNotify_MuzzleFlash::UIDAnimNotify_MuzzleFlash()
{
//~ Begin Sound
	VolumeMultiplier = 1.0f;
	PitchMultiplier = 1.0f;
	bFollowOwner = true;
#if WITH_EDITORONLY_DATA
	bPreviewIgnoreAttenuation = false;
#endif
//~ End Sound

//~ Begin Particles
	Scale = FVector::OneVector;
	bAbsoluteScale = false;
	bAttachParticles = true;
//~ End Particles

#if WITH_EDITORONLY_DATA
	NotifyColor = FColor(196, 142, 255, 255);
	bPreviewIgnoreAttenuation = false;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Initialize
void UIDAnimNotify_MuzzleFlash::PostLoad() // UObject
{
	Super::PostLoad();

	RotationOffsetQuat = FQuat(RotationOffset);
}
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
void UIDAnimNotify_MuzzleFlash::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	if (PropertyChangedEvent.MemberProperty && PropertyChangedEvent.MemberProperty->GetFName() == GET_MEMBER_NAME_CHECKED(ThisClass, RotationOffset))
	{
		RotationOffsetQuat = FQuat(RotationOffset);
	}
}

void UIDAnimNotify_MuzzleFlash::ValidateAssociatedAssets() // UAnimNotify
{
	static const FName NAME_AssetCheck("AssetCheck");

	if (Sound != nullptr && !Sound->IsOneShot())
	{
		UObject* ContainingAsset = GetContainingAsset();

		FMessageLog AssetCheckLog(NAME_AssetCheck);

		const FText MessageLooping = FText::Format(
			NSLOCTEXT("AnimNotify", "Sound_ShouldNotLoop", "Sound {0} used in anim notify for asset {1} is set to looping, but the slot is a one-shot (it won't be played to avoid leaking an instance per notify)."),
			FText::AsCultureInvariant(Sound->GetPathName()),
			FText::AsCultureInvariant(ContainingAsset->GetPathName()));
		AssetCheckLog.Warning()
			->AddToken(FUObjectToken::Create(ContainingAsset))
			->AddToken(FTextToken::Create(MessageLooping));

		if (GIsEditor)
		{
			AssetCheckLog.Notify(MessageLooping, EMessageSeverity::Warning, /*bForce=*/ true);
		}
	}
	if ((NiagaraSystem != nullptr) && (NiagaraSystem->IsLooping()))
	{
		UObject* ContainingAsset = GetContainingAsset();

		FMessageLog AssetCheckLog(NAME_AssetCheck);

		const FText MessageLooping = FText::Format(
			NSLOCTEXT("AnimNotify", "NiagaraSystem_ShouldNotLoop", "Niagara system {0} used in anim notify for asset {1} is set to looping, but the slot is a one-shot (it won't be played to avoid leaking a component per notify)."),
			FText::AsCultureInvariant(NiagaraSystem->GetPathName()),
			FText::AsCultureInvariant(ContainingAsset->GetPathName()));
		AssetCheckLog.Warning()
			->AddToken(FUObjectToken::Create(ContainingAsset))
			->AddToken(FTextToken::Create(MessageLooping));

		if (GIsEditor)
		{
			AssetCheckLog.Notify(MessageLooping, EMessageSeverity::Warning, /*bForce=*/ true);
		}
	}
}
#endif
//~ End Editor

//~ Begin Notify
FString UIDAnimNotify_MuzzleFlash::GetNotifyName_Implementation() const // UAnimNotify
{
	if (Sound && NiagaraSystem)
	{
		return Sound->GetName() + TEXT(" & ") + NiagaraSystem->GetName();
	}
	else if (Sound)
	{
		return Sound->GetName();
	}
	else if (NiagaraSystem)
	{
		return NiagaraSystem->GetName();
	}
	return Super::GetNotifyName_Implementation();
}

void UIDAnimNotify_MuzzleFlash::Notify(USkeletalMeshComponent* InMeshComponent, UAnimSequenceBase* InAnimationSequenceBase, const FAnimNotifyEventReference& InEventReference) // UAnimNotify
{
	if (APawn* OwnerPawn = InMeshComponent->GetOwner<APawn>())
	{
		if (InMeshComponent->bOwnerNoSee && OwnerPawn->IsLocallyViewed())
		{
			return;
		}
		else if (InMeshComponent->bOnlyOwnerSee && !OwnerPawn->IsLocallyViewed())
		{
			return;
		}
	}
	SpawnedParticleSystem = SpawnParticleSystem(InMeshComponent, InAnimationSequenceBase);

	SpawnSound(InMeshComponent, InAnimationSequenceBase);
}
//~ End Notify

//~ Begin Sound
void UIDAnimNotify_MuzzleFlash::SpawnSound(USkeletalMeshComponent* InMeshComponent, UAnimSequenceBase* InAnimationSequenceBase)
{
	if (Sound && InMeshComponent)
	{
		if (!Sound->IsOneShot())
		{
			UE_LOG(LogTemp, Warning, TEXT("IDAnimNotify_MuzzleFlash notify: Animation %s tried to play a sound asset which is not a one-shot: '%s'. Spawning suppressed."), *GetNameSafe(InAnimationSequenceBase), *GetNameSafe(Sound));
			return;
		}
#if WITH_EDITORONLY_DATA
		UWorld* World = InMeshComponent->GetWorld();
		if (bPreviewIgnoreAttenuation && World && World->WorldType == EWorldType::EditorPreview)
		{
			UGameplayStatics::PlaySound2D(World, Sound, VolumeMultiplier, PitchMultiplier);
		}
		else
#endif
		{
			if (bFollowOwner)
			{
				UGameplayStatics::SpawnSoundAttached(Sound, InMeshComponent, AttachmentPoint, FVector(ForceInit), EAttachLocation::SnapToTarget, false, VolumeMultiplier, PitchMultiplier);
			}
			else
			{
				UGameplayStatics::PlaySoundAtLocation(InMeshComponent->GetWorld(), Sound, InMeshComponent->GetComponentLocation(), VolumeMultiplier, PitchMultiplier);
			}
		}
	}
}
//~ End Sound

//~ Begin Particles
UFXSystemComponent* UIDAnimNotify_MuzzleFlash::GetSpawnedParticleSystem()
{
	return SpawnedParticleSystem;
}

UFXSystemComponent* UIDAnimNotify_MuzzleFlash::SpawnParticleSystem(USkeletalMeshComponent* InMeshComponent, UAnimSequenceBase* InSequenceAnimationBase)
{
	UFXSystemComponent* OutComponent = nullptr;

	if (NiagaraSystem != nullptr)
	{
		if (NiagaraSystem->IsLooping())
		{
			return OutComponent;
		}
		if (bAttachParticles)
		{
			OutComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(NiagaraSystem, InMeshComponent, AttachmentPoint, LocationOffset, RotationOffset, EAttachLocation::KeepRelativeOffset, true);
		}
		else
		{
			const FTransform MeshTransform = InMeshComponent->GetSocketTransform(AttachmentPoint);
			OutComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(InMeshComponent->GetWorld(), NiagaraSystem, MeshTransform.TransformPosition(LocationOffset), (MeshTransform.GetRotation() * RotationOffsetQuat).Rotator(), FVector::OneVector, true);
		}
		if (OutComponent != nullptr)
		{
			OutComponent->SetUsingAbsoluteScale(bAbsoluteScale);
			OutComponent->SetRelativeScale3D_Direct(Scale);
		}
	}
	return OutComponent;
}
//~ End Particles

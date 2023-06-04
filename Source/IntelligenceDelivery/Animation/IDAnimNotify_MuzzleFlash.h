// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/AnimNotifies/AnimNotify.h"

#include "IDAnimNotify_MuzzleFlash.generated.h"

/**
 *	Combination of play sound and particles notifies with owner visibility check
 */
UCLASS(const, HideCategories = Object, CollapseCategories, Config = Game, meta = (DisplayName = "Muzzle Flash"))
class INTELLIGENCEDELIVERY_API UIDAnimNotify_MuzzleFlash : public UAnimNotify
{
	GENERATED_BODY()
	
public:

	UIDAnimNotify_MuzzleFlash();

//~ Begin Initialize
protected:
	virtual void PostLoad() override; // UObject
//~ End Initialize

//~ Begin Editor
protected:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override; // UObject
	virtual void ValidateAssociatedAssets() override; // UAnimNotify
#endif
//~ End Editor
	
//~ Begin Notify
protected:
	virtual FString GetNotifyName_Implementation() const override; // UAnimNotify
	virtual void Notify(USkeletalMeshComponent* InMeshComponent, UAnimSequenceBase* InAnimationSequenceBase, const FAnimNotifyEventReference& InEventReference) override; // UAnimNotify
//~ End Notify

//~ Begin Common
public:

	UPROPERTY(Category = "Common", EditAnywhere, BlueprintReadWrite, meta=(EditCondition="bFollow", ExposeOnSpawn = true))
	FName AttachmentPoint;
//~ End Common

//~ Begin Sound
public:

	UPROPERTY(Category = "Sound", EditAnywhere, BlueprintReadWrite, meta = (ExposeOnSpawn = true))
	TObjectPtr<USoundBase> Sound;

	UPROPERTY(Category = "Sound", EditAnywhere, BlueprintReadWrite, meta = (ExposeOnSpawn = true))
	float VolumeMultiplier;

	UPROPERTY(Category = "Sound", EditAnywhere, BlueprintReadWrite, meta = (ExposeOnSpawn = true))
	float PitchMultiplier;

	UPROPERTY(Category = "Sound", EditAnywhere, BlueprintReadWrite)
	uint32 bFollowOwner:1;

#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Sound", EditAnywhere, Config)
	uint32 bPreviewIgnoreAttenuation:1;
#endif
protected:
	void SpawnSound(USkeletalMeshComponent* InMeshComponent, UAnimSequenceBase* InSequenceAnimationBase);
//~ End Sound

//~ Begin Particles
public:
	
	UFUNCTION(Category = "Particles", BlueprintCallable)
	UFXSystemComponent* GetSpawnedParticleSystem();

	UPROPERTY(Category = "Particles", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UNiagaraSystem> NiagaraSystem;

	UPROPERTY(Category = "Particles", EditAnywhere, BlueprintReadWrite)
	FVector LocationOffset;

	UPROPERTY(Category = "Particles", EditAnywhere, BlueprintReadWrite)
	FRotator RotationOffset;

	UPROPERTY(Category = "Particles", EditAnywhere)
	FVector Scale;

	UPROPERTY(Category = "Particles", EditAnywhere, AdvancedDisplay)
	bool bAbsoluteScale;

	UPROPERTY(Category = "Particles", EditAnywhere, AdvancedDisplay)
	bool bAttachParticles;

protected:
	UFXSystemComponent* SpawnParticleSystem(USkeletalMeshComponent* InMeshComponent, UAnimSequenceBase* InAnimationSequenceBase);

	UPROPERTY()
	TObjectPtr<UFXSystemComponent> SpawnedParticleSystem;

	FQuat RotationOffsetQuat;
//~ End Particles
};

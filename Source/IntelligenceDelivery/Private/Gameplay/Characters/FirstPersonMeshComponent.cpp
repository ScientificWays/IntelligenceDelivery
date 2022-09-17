// Scientific Ways

#include "Gameplay/Characters/FirstPersonMeshComponent.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Camera/IDPlayerCameraManager.h"

static TAutoConsoleVariable<float> CVarFOVFPS(
	TEXT("FOVFPS"),
	90.0f,
	TEXT("Modify the FOV of first person meshes."),
	ECVF_SetByGameSetting);

UFirstPersonMeshComponent::UFirstPersonMeshComponent()
{
	//OverrideFOV = 90.0f;
}

//~ Begin Initialize
void UFirstPersonMeshComponent::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		LocalPlayerController = IDGameState->GetLocalPlayerController();

		check(LocalPlayerController);

		LocalPlayerCameraManager = LocalPlayerController->GetIDPlayerCameraManager();
	}
}
//~ End Initialize

//~ Begin FOV
FMatrix UFirstPersonMeshComponent::GetRenderMatrix() const // UPrimitiveComponent
{
	// Source: https://sahildhanju.com/posts/render-first-person-fov/
	if (LocalPlayerController == nullptr || LocalPlayerCameraManager == nullptr)
	{
		return Super::GetRenderMatrix();
	}
	const float WorldFOV = LocalPlayerCameraManager->GetFOVAngle();

	const float FirstPersonFOV = CVarFOVFPS.GetValueOnGameThread() * (WorldFOV / LocalPlayerCameraManager->DefaultFOV);

	FVector ViewOrigin;

	FRotator ViewRotation;

	LocalPlayerController->GetPlayerViewPoint(ViewOrigin, ViewRotation);

	const float WorldHalfFOVRadians = FMath::DegreesToRadians(FMath::Max(0.001f, WorldFOV)) * 0.5f;

	const float OverrideHalfFOVRadians = FMath::DegreesToRadians(FMath::Max(0.001f, FirstPersonFOV)) * 0.5f;

	const float FOVRatio = WorldHalfFOVRadians / OverrideHalfFOVRadians;

	const FMatrix PerspectiveAdjustmentMatrix = FMatrix(
		FPlane(FOVRatio, 0, 0, 0),
		FPlane(0, FOVRatio, 0, 0),
		FPlane(0, 0, 1, 0),
		FPlane(0, 0, 0, 1));

	FMatrix ViewRotationMatrix = FInverseRotationMatrix(ViewRotation) * FMatrix(
		FPlane(0, 0, 1, 0),
		FPlane(1, 0, 0, 0),
		FPlane(0, 1, 0, 0),
		FPlane(0, 0, 0, 1));

	if (!ViewRotationMatrix.GetOrigin().IsNearlyZero(0.0f))
	{
		ViewOrigin += ViewRotationMatrix.InverseTransformPosition(FVector::ZeroVector);

		ViewRotationMatrix = ViewRotationMatrix.RemoveTranslation();
	}
	const FMatrix ViewMatrix = FTranslationMatrix(-ViewOrigin) * ViewRotationMatrix;

	const FMatrix InverseViewMatrix = FTranslationMatrix(-ViewMatrix.GetOrigin()) * ViewMatrix.RemoveTranslation().GetTransposed();

	const FMatrix AdjustedRenderMatrix = GetComponentToWorld().ToMatrixWithScale() * ViewMatrix * PerspectiveAdjustmentMatrix * InverseViewMatrix;

	return AdjustedRenderMatrix;
}
//~ End FOV

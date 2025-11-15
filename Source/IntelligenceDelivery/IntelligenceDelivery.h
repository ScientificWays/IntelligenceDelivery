// Scientific Ways

#pragma once

#include "CoreMinimal.h"

#include "EngineUtils.h"
#include "Async/Async.h"
#include "AudioDevice.h"
#include "InputAction.h"
#include "AIController.h"
#include "AttributeSet.h"
#include "NavigationPath.h"
#include "Misc/MapErrors.h"
#include "Sound/SoundMix.h"
#include "NavigationData.h"
#include "WorldCollision.h"
#include "MetasoundSource.h"
#include "Sound/SoundClass.h"
#include "GameMapsSettings.h"
#include "DrawDebugHelpers.h"
#include "NavigationSystem.h"
#include "NiagaraComponent.h"
#include "Engine/DataTable.h"
#include "Engine/DataAsset.h"
#include "Engine/TriggerBox.h"
#include "Net/UnrealNetwork.h"
#include "Logging/LogMacros.h"
#include "UObject/Interface.h"
#include "Misc/UObjectToken.h"
#include "Curves/CurveFloat.h"
#include "GameFramework/HUD.h"
#include "WheeledVehiclePawn.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Info.h"
#include "LevelSequencePlayer.h"
#include "Engine/DamageEvents.h"
#include "GameplayEffectTypes.h"
#include "Engine/GameInstance.h"
#include "InputMappingContext.h"
#include "EnhancedPlayerInput.h"
#include "Engine/AssetManager.h"
#include "OnlineSubsystemUtils.h"
#include "OnlineSubsystemTypes.h"
#include "Blueprint/UserWidget.h"
#include "Engine/TriggerVolume.h"
#include "AbilitySystemGlobals.h"
#include "Engine/OverlapResult.h"
#include "OnlineSessionSettings.h"
#include "Slate/WidgetTransform.h"
#include "NavMesh/RecastNavMesh.h"
#include "Camera/CameraModifier.h"
#include "NavigationSystemTypes.h"
#include "Camera/CameraShakeBase.h"
#include "Animation/AnimInstance.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "Engine/SplineMeshActor.h"
#include "BehaviorTree/BTService.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/SplineMeshActor.h"
#include "GameFramework/SaveGame.h"
#include "Quartz/QuartzSubsystem.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LevelScriptActor.h"
#include "DetourCrowd/DetourCrowd.h"
#include "GameFramework/Character.h"
#include "GameplayEffectExtension.h"
#include "Components/BoxComponent.h"
#include "Navigation/CrowdManager.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Engine/StreamableManager.h"
#include "Engine/DeveloperSettings.h"
#include "Perception/AISense_Sight.h"
#include "BehaviorTree/BTDecorator.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Components/ArrowComponent.h"
#include "Components/AudioComponent.h"
#include "Components/BrushComponent.h"
#include "Components/DecalComponent.h"
#include "Components/ShapeComponent.h"
#include "FindSessionsCallbackProxy.h"
#include "Abilities/GameplayAbility.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/PlayerState.h"
#include "Interfaces/IPluginManager.h"
#include "PlayerMappableInputConfig.h"
#include "Perception/AISense_Damage.h"
#include "Perception/AISense_Hearing.h"
#include "PhysicsEngine/BodyInstance.h"
#include "GameFramework/GameModeBase.h"
#include "NavigationInvokerComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SplineComponent.h"
#include "Engine/InstancedStaticMesh.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/InputSettings.h"
#include "GameFramework/WorldSettings.h"
#include "GameFramework/PhysicsVolume.h"
#include "GameFramework/SpectatorPawn.h"
#include "Quartz/AudioMixerClockHandle.h"
#include "Animation/AimOffsetBlendSpace.h"
#include "Components/BillboardComponent.h"
#include "Components/SpotLightComponent.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "GameFramework/GameUserSettings.h"
#include "Navigation/CrowdAgentInterface.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Components/SplineMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Animation/AimOffsetBlendSpace1D.h"
#include "Perception/AISenseConfig_Damage.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnvironmentQuery/EnvQueryContext.h"
#include "Perception/AIPerceptionComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnvironmentQuery/EnvQueryContext.h"
#include "Camera/CameraModifier_CameraShake.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Navigation/CrowdFollowingComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "PhysicsEngine/PhysicsCollisionHandler.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"

DECLARE_LOG_CATEGORY_EXTERN(LogServer, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogGameplay, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogProcedural, Log, All);

#define MASK_Override(Mask, Flags)				(Mask = Flags)
#define MASK_Add(Mask, Flags)					(Mask |= Flags)
#define MASK_Remove(Mask, Flags)				(Mask &= ~(Flags))
#define MASK_Clear(Mask)						(Mask = 0)
#define MASK_HasAny(Mask, Flags)				((Mask & Flags) > 0)
#define MASK_HasOnly(Mask, Flags)				(Mask == Flags)
#define MASK_HasAll(Mask, Flags)				((Mask & Flags) == Flags)

#define MASK_None								NULL

#define TArray_RandomIndex(Array)				(FMath::RandRange(0, Array.Num() - 1))
#define TArray_Random(Array)					(Array[TArray_RandomIndex(Array)])
#define TArray_RandomIndexStream(Stream, Array)	(Stream.RandRange(0, Array.Num() - 1))
#define TArray_RandomStream(Stream, Array)		(Array[TArray_RandomIndexStream(Stream, Array)])

#define TraceTypeQuery_Visibility				ETraceTypeQuery::TraceTypeQuery1
#define TraceTypeQuery_Camera					ETraceTypeQuery::TraceTypeQuery2
#define TraceTypeQuery_Shoot					ETraceTypeQuery::TraceTypeQuery3
#define TraceTypeQuery_Interact					ETraceTypeQuery::TraceTypeQuery4
#define TraceTypeQuery_OnlyCharacterIgnore		ETraceTypeQuery::TraceTypeQuery5
#define TraceTypeQuery_Melee					ETraceTypeQuery::TraceTypeQuery6
#define TraceTypeQuery_OverlapAllShapes			ETraceTypeQuery::TraceTypeQuery7

#define ECC_Shoot								ECollisionChannel::ECC_GameTraceChannel1
#define ECC_Interact							ECollisionChannel::ECC_GameTraceChannel2
#define ECC_OnlyCharacterIgnore					ECollisionChannel::ECC_GameTraceChannel5
#define ECC_OverlapAllShapes					ECollisionChannel::ECC_GameTraceChannel10

#define ObjectTypeQuery_WorldStatic				EObjectTypeQuery::ObjectTypeQuery1
#define ObjectTypeQuery_WorldDynamic			EObjectTypeQuery::ObjectTypeQuery2
#define ObjectTypeQuery_Pawn					EObjectTypeQuery::ObjectTypeQuery3
#define ObjectTypeQuery_PhysicsBody				EObjectTypeQuery::ObjectTypeQuery4
#define ObjectTypeQuery_Vehicle					EObjectTypeQuery::ObjectTypeQuery5
#define ObjectTypeQuery_Destructible			EObjectTypeQuery::ObjectTypeQuery6
#define ObjectTypeQuery_PawnA					EObjectTypeQuery::ObjectTypeQuery7
#define ObjectTypeQuery_PawnB					EObjectTypeQuery::ObjectTypeQuery8
#define ObjectTypeQuery_Building				EObjectTypeQuery::ObjectTypeQuery9
#define ObjectTypeQuery_Driver					EObjectTypeQuery::ObjectTypeQuery10
#define ObjectTypeQuery_Volume					EObjectTypeQuery::ObjectTypeQuery11

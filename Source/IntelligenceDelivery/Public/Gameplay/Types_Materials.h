// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Materials.generated.h"

UENUM(BlueprintType)
enum class ECharacterSkinType : uint8
{
	Default,
	DefaultDirty,
	Alternative,
	AlternativeDirty
};

UENUM(BlueprintType)
enum class EOutlineType : uint8
{
	None = 0u,
	Always = 1u,
	IfNotVisible = 2u
};

USTRUCT(BlueprintType)
struct FOutlineData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Outline", EditDefaultsOnly, BlueprintReadOnly)
	EOutlineType OutlineType;

	UPROPERTY(Category = "Outline", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "OutlineType != EOutlineType::None"))
	FLinearColor OutlineColor;

	UPROPERTY(Category = "Outline", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "OutlineType != EOutlineType::None", ClampMin = "0.0"))
	float OutlineWidth;
};

namespace FDefaultOutlineData
{
	const FOutlineData Empty = FOutlineData();
}

USTRUCT(BlueprintType)
struct FPrimitiveMaterialData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Material", BlueprintReadWrite)
	TArray<TObjectPtr<UMaterialInterface>> MaterialArray;
};

USTRUCT(BlueprintType)
struct FGeometryMaterialData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Materials, Transient, EditInstanceOnly)
	FVector TextureSize;

	UPROPERTY(Category = Materials, Transient, EditInstanceOnly)
	FVector TextureOffset;

	UPROPERTY(Category = Materials, Transient, EditInstanceOnly, meta = (ClampMin = "-180.0", ClampMax = "180.0"))
	float TextureRotation;
};

namespace FDefaultGeometryMaterialData
{
	static const FGeometryMaterialData Initial = { {100.0f, 100.0f, 100.0f}, {0.0f, 0.0f, 0.0f}, 0.0f };
}

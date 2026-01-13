#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Core/Types/ColonyEnums.h"
#include "ColonyBiomeData.generated.h"

USTRUCT(BlueprintType)
struct FColonyBiomeVisualInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EColonyBiome Biome;

	UPROPERTY(EditAnywhere)
	UStaticMesh* Mesh;

	UPROPERTY(EditAnywhere)
	FLinearColor DebugColor; // Цвет для дебага или Tint материала
};

/**
 * Конфиг для визуализации биомов.
 */
UCLASS()
class GOODSIMSIMULATOR_API UColonyBiomeData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Config")
	TArray<FColonyBiomeVisualInfo> Biomes;

	// Хелпер для поиска
	const FColonyBiomeVisualInfo* GetBiomeInfo(EColonyBiome InBiome) const
	{
		for (const auto& Info : Biomes)
		{
			if (Info.Biome == InBiome) return &Info;
		}
		return nullptr;
	}
};
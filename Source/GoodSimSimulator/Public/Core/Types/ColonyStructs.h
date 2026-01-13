#pragma once

#include "CoreMinimal.h"
#include "ColonyEnums.h"
#include "ColonyStructs.generated.h"

USTRUCT(BlueprintType)
struct FColonyTileData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FIntVector2 Coordinates = FIntVector2::ZeroValue;

	UPROPERTY(BlueprintReadOnly)
	EColonyBiome BiomeType = EColonyBiome::None;

	UPROPERTY(BlueprintReadOnly)
	float HeightValue = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	EColonyResourceType ResourceType = EColonyResourceType::None;
    
    UPROPERTY(BlueprintReadOnly)
    uint8 ResourceVariant = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 RegionID = -1;

    UPROPERTY(BlueprintReadOnly)
    bool bIsRiver = false;

	FColonyTileData() {}
	FColonyTileData(FIntVector2 InCoords, EColonyBiome InBiome, float InHeight)
		: Coordinates(InCoords), BiomeType(InBiome), HeightValue(InHeight) {}
};

USTRUCT(BlueprintType)
struct FColonyWorldGenerationConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MapSize = 128;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Seed = 1337;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NoiseFrequency = 0.01f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SeaLevel = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MountainLevel = 0.8f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 RiverCount = 15;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 TerrainSteps = 12;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 BorderSize = 6;

    // ТЕМА МИРА (Вместо ручных Temp/Moist)
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EColonyWorldTheme WorldTheme = EColonyWorldTheme::Temperate;
};
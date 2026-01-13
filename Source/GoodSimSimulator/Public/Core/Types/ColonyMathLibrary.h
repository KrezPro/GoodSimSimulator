#pragma once

#include "CoreMinimal.h"
#include "Core/Types/ColonyEnums.h"

class GOODSIMSIMULATOR_API FColonyMathLibrary
{
public:
	static const float TileSize;

	static FVector GridToWorld(const FIntVector2& GridCoords, float Height = 0.0f);
	static FIntVector2 WorldToGrid(const FVector& WorldCoords);

	static float GetNoise2D(float X, float Y, int32 Seed, float Frequency);
	
    // Устарело, но оставим для совместимости
    static EColonyBiome GetBiomeByHeight(float Height, float SeaLevel, float MountainLevel);

    // Новая система: Биом зависит от Высоты, Температуры и Влажности
    static EColonyBiome GetBiomeByClimate(float Height, float Temperature, float Moisture, float SeaLevel);

    static TArray<FIntVector2> GenerateVoronoiCenters(int32 MapSize, int32 Count, int32 Seed);
    static int32 GetClosestRegionIndex(const FIntVector2& Coords, const TArray<FIntVector2>& Centers, float& OutDistSq);

private:
	static float PerlinNoise(float X, float Y);
};
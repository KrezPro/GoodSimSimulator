#include "Core/Types/ColonyMathLibrary.h"
#include "Core/Types/ColonyEnums.h"

const float FColonyMathLibrary::TileSize = 200.0f;

FVector FColonyMathLibrary::GridToWorld(const FIntVector2& GridCoords, float Height)
{
	return FVector(GridCoords.X * TileSize, GridCoords.Y * TileSize, Height * 100.0f);
}

FIntVector2 FColonyMathLibrary::WorldToGrid(const FVector& WorldCoords)
{
	return FIntVector2(FMath::RoundToInt(WorldCoords.X / TileSize), FMath::RoundToInt(WorldCoords.Y / TileSize));
}

float FColonyMathLibrary::GetNoise2D(float X, float Y, int32 Seed, float Frequency)
{
	float SeedOffset = (float)(Seed % 10000);
	float SampleX = (X + SeedOffset) * Frequency;
	float SampleY = (Y + SeedOffset) * Frequency;
	float Noise = FMath::PerlinNoise2D(FVector2D(SampleX, SampleY));
	// Возвращаем 0..1
	return (Noise + 1.0f) * 0.5f;
}

EColonyBiome FColonyMathLibrary::GetBiomeByHeight(float Height, float SeaLevel, float MountainLevel)
{
    return GetBiomeByClimate(Height, 0.0f, 0.0f, SeaLevel);
}

EColonyBiome FColonyMathLibrary::GetBiomeByClimate(float Height, float Temperature, float Moisture, float SeaLevel)
{
    // --- 1. ОКЕАН ---
    if (Height < SeaLevel * 0.5f) return EColonyBiome::DeepWater;
    if (Height < SeaLevel) return EColonyBiome::Water;

    // --- 2. ЭФФЕКТИВНАЯ ТЕМПЕРАТУРА ---
    // Temperature приходит в диапазоне -1..1
    // Охлаждение от высоты: чем выше, тем холоднее.
    // Коэффициент 2.0 значит, что на высоте MountainLevel (0.8) похолодание будет сильным.
    float AltitudeCooling = (Height - SeaLevel) * 2.0f; 
    float EffectiveTemp = Temperature - AltitudeCooling;

    // --- 3. ОПРЕДЕЛЕНИЕ БИОМА ---

    // -- ЛЕДНИК / СНЕГ --
    // Только если реально холодно
    if (EffectiveTemp < -0.4f)
    {
        return EColonyBiome::Snow; 
    }

    // -- ПЛЯЖ (Естественный, по высоте) --
    // Если мы чуть выше воды и не совсем в морозе (чтобы не было песчаных пляжей в Антарктиде)
    if (Height < SeaLevel + 0.04f && EffectiveTemp > -0.3f)
    {
        return EColonyBiome::Sand;
    }

    // -- ГОРЫ --
    // Если высоко, но не снег (каменистые пики)
    if (Height > 0.8f)
    {
        return EColonyBiome::Mountain; 
    }

    // -- ПУСТЫНЯ --
    // Жарко (> 0.4) и Сухо (< -0.2)
    // Moisture тоже ожидаем в диапазоне -1..1
    if (EffectiveTemp > 0.4f && Moisture < -0.2f)
    {
        return EColonyBiome::Sand;
    }

    // -- ЛЕС --
    // Влажно (> 0.1)
    if (Moisture > 0.1f)
    {
        // Если холодно, но не снег -> Хвойный лес (Тайга) будет определена через ресурсы, тут просто Forest
        return EColonyBiome::Forest;
    }

    // -- РАВНИНА (ТРАВА) --
    // Всё остальное
    return EColonyBiome::Grass;
}

TArray<FIntVector2> FColonyMathLibrary::GenerateVoronoiCenters(int32 MapSize, int32 Count, int32 Seed)
{
    TArray<FIntVector2> Centers;
    FRandomStream Stream(Seed);
    for(int32 i = 0; i < Count; i++)
    {
        int32 X = Stream.RandRange(2, MapSize - 3);
        int32 Y = Stream.RandRange(2, MapSize - 3);
        Centers.Add(FIntVector2(X, Y));
    }
    return Centers;
}

int32 FColonyMathLibrary::GetClosestRegionIndex(const FIntVector2& Coords, const TArray<FIntVector2>& Centers, float& OutDistSq)
{
    int32 ClosestIndex = -1;
    float MinDistSq = MAX_flt;
    for (int32 i = 0; i < Centers.Num(); i++)
    {
        float DistSq = FVector2D::DistSquared(FVector2D(Coords), FVector2D(Centers[i]));
        if (DistSq < MinDistSq)
        {
            MinDistSq = DistSq;
            ClosestIndex = i;
        }
    }
    OutDistSq = MinDistSq;
    return ClosestIndex;
}

float FColonyMathLibrary::PerlinNoise(float X, float Y)
{
    return FMath::PerlinNoise2D(FVector2D(X, Y));
}
#include "Systems/Generation/Themes/ColonyTheme_Tropical.h"
#include "Core/Types/ColonyMathLibrary.h"

void UColonyTheme_Tropical::GetClimateModifiers(float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence) const
{
    OutBaseTemp = 0.5f;  // Тепло
    OutBaseMoist = 0.8f; // Очень влажно
    OutNoiseInfluence = 0.5f;
}

void UColonyTheme_Tropical::GetResourceRules(int32 X, int32 Y, EColonyBiome Biome, float Temp, int32 Seed, EColonyResourceType& OutResource, uint8& OutVariant) const
{
    OutResource = EColonyResourceType::None;
    OutVariant = 0;

    float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Seed + 10000, 0.05f);

    // Джунгли очень плотные
    if (Biome == EColonyBiome::Forest && Dens > 0.3f) 
    { 
        OutResource = EColonyResourceType::Wood; 
    } 
    else if (Biome == EColonyBiome::Grass && Dens > 0.7f) 
    { 
        OutResource = EColonyResourceType::Wood; 
    }
    // Горы: Железо
    else if (Biome == EColonyBiome::Mountain) 
    {
         float Iron = FColonyMathLibrary::GetNoise2D(X, Y, Seed + 20000, 0.06f);
         if (Iron > 0.7f) OutResource = EColonyResourceType::Iron;
         else if (Dens > 0.3f) OutResource = EColonyResourceType::Stone;
    }
}

FLinearColor UColonyTheme_Tropical::GetBiomeColor(EColonyBiome Biome) const
{
    switch(Biome) {
        case EColonyBiome::Water: return FLinearColor(0.0f, 0.8f, 0.7f); // Teal/Azure Water
        case EColonyBiome::Sand:  return FLinearColor(1.0f, 1.0f, 0.8f); // White Sand
        case EColonyBiome::Grass: return FLinearColor(0.1f, 0.8f, 0.2f); // Bright Green
        case EColonyBiome::Forest:return FLinearColor(0.0f, 0.5f, 0.1f); // Deep Jungle Green
        case EColonyBiome::Mountain:return FLinearColor(0.3f, 0.3f, 0.3f);
        default: return Super::GetBiomeColor(Biome);
    }
}

FLinearColor UColonyTheme_Tropical::GetResourceColor(EColonyResourceType Resource, uint8 Variant) const
{
    if (Resource == EColonyResourceType::Wood) return FLinearColor(0.2f, 0.7f, 0.2f); // Bright Palm Leaf
    if (Resource == EColonyResourceType::Stone) return FLinearColor(0.4f, 0.4f, 0.4f);
    return FLinearColor::White;
}
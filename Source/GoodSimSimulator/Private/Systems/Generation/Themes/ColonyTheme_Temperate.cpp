#include "Systems/Generation/Themes/ColonyTheme_Temperate.h"
#include "Core/Types/ColonyMathLibrary.h"

void UColonyTheme_Temperate::GetClimateModifiers(float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence) const
{
    // Нейтральные значения, полный хаос (шум решает всё)
    OutBaseTemp = 0.0f; 
    OutBaseMoist = 0.0f; 
    OutNoiseInfluence = 0.8f;
}

void UColonyTheme_Temperate::GetResourceRules(int32 X, int32 Y, EColonyBiome Biome, float Temp, int32 Seed, EColonyResourceType& OutResource, uint8& OutVariant) const
{
    OutResource = EColonyResourceType::None;
    OutVariant = 0; // Default Oak

    float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Seed + 10000, 0.05f);

    // Лес: Дубы
    if (Biome == EColonyBiome::Forest && Dens > 0.35f) 
    { 
        OutResource = EColonyResourceType::Wood; 
    }
    // Равнины: Редкие дубы
    else if (Biome == EColonyBiome::Grass && Dens > 0.65f) 
    { 
        OutResource = EColonyResourceType::Wood; 
    }
    // Горы: Железо и Камень
    else if (Biome == EColonyBiome::Mountain) 
    {
         float Iron = FColonyMathLibrary::GetNoise2D(X, Y, Seed + 20000, 0.06f);
         if (Iron > 0.7f) OutResource = EColonyResourceType::Iron;
         else if (Dens > 0.3f) OutResource = EColonyResourceType::Stone;
    }
}

FLinearColor UColonyTheme_Temperate::GetBiomeColor(EColonyBiome Biome) const
{
    switch(Biome) {
        case EColonyBiome::Water: return FLinearColor(0.0f, 0.4f, 0.9f);
        case EColonyBiome::Sand:  return FLinearColor(1.0f, 0.9f, 0.6f);
        case EColonyBiome::Grass: return FLinearColor(0.2f, 0.7f, 0.2f); // Классический зеленый
        case EColonyBiome::Forest:return FLinearColor(0.1f, 0.5f, 0.1f);
        case EColonyBiome::Mountain:return FLinearColor(0.4f, 0.4f, 0.4f);
        default: return Super::GetBiomeColor(Biome);
    }
}

FLinearColor UColonyTheme_Temperate::GetResourceColor(EColonyResourceType Resource, uint8 Variant) const
{
    if (Resource == EColonyResourceType::Wood) return FLinearColor(0.1f, 0.6f, 0.1f); // Green Oak
    if (Resource == EColonyResourceType::Iron) return FLinearColor(0.7f, 0.3f, 0.1f);
    return FLinearColor(0.3f, 0.3f, 0.3f);
}
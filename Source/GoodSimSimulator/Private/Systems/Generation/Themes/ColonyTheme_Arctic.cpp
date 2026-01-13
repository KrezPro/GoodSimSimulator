#include "Systems/Generation/Themes/ColonyTheme_Arctic.h"
#include "Core/Types/ColonyMathLibrary.h"

void UColonyTheme_Arctic::GetClimateModifiers(float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence) const
{
    OutBaseTemp = -0.9f; // Очень холодно
    OutBaseMoist = 0.0f;
    OutNoiseInfluence = 0.3f; // Мало вариативности (в основном снег)
}

void UColonyTheme_Arctic::GetResourceRules(int32 X, int32 Y, EColonyBiome Biome, float Temp, int32 Seed, EColonyResourceType& OutResource, uint8& OutVariant) const
{
    OutResource = EColonyResourceType::None;
    OutVariant = 0;

    float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Seed + 10000, 0.05f);

    // В арктике Grass и Forest покрыты снегом, но там растут Елки
    if ((Biome == EColonyBiome::Grass || Biome == EColonyBiome::Forest || Biome == EColonyBiome::Snow) && Dens > 0.5f) 
    { 
        OutResource = EColonyResourceType::Wood; 
        OutVariant = 2; // Variant 2 = Pine
    }
    else if (Biome == EColonyBiome::Mountain && Dens > 0.3f) 
    { 
        OutResource = EColonyResourceType::Stone; 
    }
}

FLinearColor UColonyTheme_Arctic::GetBiomeColor(EColonyBiome Biome) const
{
    switch(Biome) {
        case EColonyBiome::Water: return FLinearColor(0.6f, 0.8f, 1.0f); // Ice/Slush
        case EColonyBiome::Sand:  return FLinearColor(0.5f, 0.5f, 0.6f); // Grey Gravel
        case EColonyBiome::Grass: return FLinearColor(0.9f, 0.95f, 1.0f); // Snow (replacing grass)
        case EColonyBiome::Forest:return FLinearColor(0.8f, 0.9f, 1.0f); // Deep Snow
        case EColonyBiome::Mountain:return FLinearColor(0.2f, 0.2f, 0.3f); // Dark Ice Rock
        case EColonyBiome::Snow:  return FLinearColor::White;
        default: return FLinearColor::White;
    }
}

FLinearColor UColonyTheme_Arctic::GetResourceColor(EColonyResourceType Resource, uint8 Variant) const
{
    if (Resource == EColonyResourceType::Wood) return FLinearColor(0.05f, 0.2f, 0.05f); // Dark Pine Green
    if (Resource == EColonyResourceType::Stone) return FLinearColor(0.2f, 0.2f, 0.3f); // Cold Stone
    return FLinearColor::White;
}
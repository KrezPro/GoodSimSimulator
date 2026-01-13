#include "Systems/Generation/Themes/ColonyTheme_Desert.h"
#include "Core/Types/ColonyMathLibrary.h"

void UColonyTheme_Desert::GetClimateModifiers(float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence) const
{
    OutBaseTemp = 0.8f;   // Очень жарко
    OutBaseMoist = -0.8f; // Очень сухо
    OutNoiseInfluence = 0.3f; // Мало вариативности (сплошной песок)
}

void UColonyTheme_Desert::GetResourceRules(int32 X, int32 Y, EColonyBiome Biome, float Temp, int32 Seed, EColonyResourceType& OutResource, uint8& OutVariant) const
{
    OutResource = EColonyResourceType::None;
    OutVariant = 0;

    float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Seed + 10000, 0.05f);

    // В песках растут кактусы
    if (Biome == EColonyBiome::Sand && Dens > 0.75f) 
    { 
        OutResource = EColonyResourceType::Wood; 
        OutVariant = 1; // Variant 1 = Cactus
    }
    // В горах красный камень
    else if (Biome == EColonyBiome::Mountain && Dens > 0.3f) 
    { 
        OutResource = EColonyResourceType::Stone; 
    }
}

FLinearColor UColonyTheme_Desert::GetBiomeColor(EColonyBiome Biome) const
{
    switch(Biome) {
        case EColonyBiome::Water: return FLinearColor(0.0f, 0.5f, 0.8f); // Oasis blue
        case EColonyBiome::Sand:  return FLinearColor(1.0f, 0.7f, 0.2f); // Reddish/Golden Sand
        case EColonyBiome::Grass: return FLinearColor(0.6f, 0.8f, 0.2f); // Yellowish Grass (Savanna like)
        case EColonyBiome::Forest:return FLinearColor(0.4f, 0.6f, 0.2f); // Palm Green
        case EColonyBiome::Mountain:return FLinearColor(0.6f, 0.4f, 0.3f); // Red Rock/Mesa
        default: return Super::GetBiomeColor(Biome);
    }
}

FLinearColor UColonyTheme_Desert::GetResourceColor(EColonyResourceType Resource, uint8 Variant) const
{
    if (Resource == EColonyResourceType::Wood) return FLinearColor(0.3f, 0.7f, 0.3f); // Cactus Green
    if (Resource == EColonyResourceType::Stone) return FLinearColor(0.6f, 0.4f, 0.3f); // Red Stone
    return FLinearColor::White;
}

int32 UColonyTheme_Desert::GetResourceMeshID(EColonyResourceType Resource, uint8 Variant) const
{
    // Variant 1 (Cactus) uses Cube Mesh (ID 0)
    if (Resource == EColonyResourceType::Wood && Variant == 1) return 0; 
    return Super::GetResourceMeshID(Resource, Variant);
}
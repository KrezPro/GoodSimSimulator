#include "Systems/Generation/Themes/ColonyThemeBase.h"
#include "Core/Types/ColonyMathLibrary.h"

void UColonyThemeBase::GetResourceRules(int32 X, int32 Y, EColonyBiome Biome, float Temp, int32 Seed, EColonyResourceType& OutResource, uint8& OutVariant) const
{
    // Базовая логика, переопределяется в наследниках
    OutResource = EColonyResourceType::None;
    OutVariant = 0;
}

FLinearColor UColonyThemeBase::GetBiomeColor(EColonyBiome Biome) const
{
    // Дефолтные цвета (Fallback)
    switch(Biome) {
        case EColonyBiome::Water: return FLinearColor(0.0f, 0.3f, 1.0f);
        case EColonyBiome::Sand:  return FLinearColor(1.0f, 0.9f, 0.5f);
        case EColonyBiome::Grass: return FLinearColor(0.1f, 0.6f, 0.1f);
        case EColonyBiome::Forest:return FLinearColor(0.05f, 0.3f, 0.05f);
        case EColonyBiome::Mountain:return FLinearColor(0.5f, 0.5f, 0.5f);
        case EColonyBiome::Snow:  return FLinearColor::White;
        default: return FLinearColor::Gray;
    }
}

FLinearColor UColonyThemeBase::GetResourceColor(EColonyResourceType Resource, uint8 Variant) const
{
    return FLinearColor::White;
}

int32 UColonyThemeBase::GetResourceMeshID(EColonyResourceType Resource, uint8 Variant) const
{
    // 0=Cube, 1=Cone, 2=Sphere
    if (Resource == EColonyResourceType::Wood) return 1; // Cone
    return 2; // Sphere (Stone)
}
#pragma once

#include "CoreMinimal.h"
#include "Systems/Generation/Themes/ColonyThemeBase.h"
#include "ColonyTheme_Arctic.generated.h"

/**
 * Арктика: Холод, лед, снег, хвойные леса.
 */
UCLASS()
class GOODSIMSIMULATOR_API UColonyTheme_Arctic : public UColonyThemeBase
{
	GENERATED_BODY()
public:
    virtual void GetClimateModifiers(float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence) const override;
    virtual void GetResourceRules(int32 X, int32 Y, EColonyBiome Biome, float Temp, int32 Seed, EColonyResourceType& OutResource, uint8& OutVariant) const override;
    virtual FLinearColor GetBiomeColor(EColonyBiome Biome) const override;
    virtual FLinearColor GetResourceColor(EColonyResourceType Resource, uint8 Variant) const override;
};
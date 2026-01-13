#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Core/Types/ColonyStructs.h"
#include "ColonyThemeBase.generated.h"

/**
 * Базовый класс для Темы мира.
 * Определяет правила генерации климата, ресурсов и цвета для визуализации.
 */
UCLASS(Abstract, BlueprintType, Blueprintable)
class GOODSIMSIMULATOR_API UColonyThemeBase : public UObject
{
	GENERATED_BODY()

public:
    // --- ГЕНЕРАЦИЯ ---
    
    // Возвращает базовые смещения температуры и влажности (-1..1)
    virtual void GetClimateModifiers(float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence) const PURE_VIRTUAL(UColonyThemeBase::GetClimateModifiers, );

    // Определяет ресурс для биома в данной теме
    virtual void GetResourceRules(
        int32 X, int32 Y, 
        EColonyBiome Biome, 
        float Temp, 
        int32 Seed, 
        EColonyResourceType& OutResource, 
        uint8& OutVariant
    ) const;

    // --- ВИЗУАЛИЗАЦИЯ ---

    // Цвет биома (Земли)
    virtual FLinearColor GetBiomeColor(EColonyBiome Biome) const;

    // Цвет ресурса (Дерева/Камня)
    virtual FLinearColor GetResourceColor(EColonyResourceType Resource, uint8 Variant) const;

    // Меш для ресурса (0=Cube, 1=Cone, 2=Sphere) - упрощенно для прототипа
    virtual int32 GetResourceMeshID(EColonyResourceType Resource, uint8 Variant) const;
};
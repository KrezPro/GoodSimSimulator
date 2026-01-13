#pragma once

#include "CoreMinimal.h"
#include "Core/Types/ColonyStructs.h"

/**
 * Вспомогательный класс для расчета биомов и климата.
 * Вынесен в отдельный файл для чистоты кода.
 */
class GOODSIMSIMULATOR_API FColonyBiomeGenerator
{
public:
    // Рассчитывает биом для конкретной точки, учитывая Тему мира
    static EColonyBiome CalculateBiome(
        int32 X, int32 Y, 
        float Height, 
        const FColonyWorldGenerationConfig& Config, 
        float& OutTemp, float& OutMoist
    );

    // Выбор ресурса на основе биома и темы
    static void CalculateResource(
        int32 X, int32 Y,
        EColonyBiome Biome,
        float Temp,
        const FColonyWorldGenerationConfig& Config,
        EColonyResourceType& OutResource,
        uint8& OutVariant
    );

private:
    static void GetThemeModifiers(EColonyWorldTheme Theme, float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence);
};
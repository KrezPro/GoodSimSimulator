#include "Systems/Generation/ColonyBiomeGenerator.h"
#include "Core/Types/ColonyMathLibrary.h"

void FColonyBiomeGenerator::GetThemeModifiers(EColonyWorldTheme Theme, float& OutBaseTemp, float& OutBaseMoist, float& OutNoiseInfluence)
{
    // Настройки климата для разных тем.
    // BaseTemp/Moist: -1.0 .. 1.0
    // NoiseInfluence: Насколько сильно случайный шум влияет на базу (0.0 - нет шума, 1.0 - полный хаос)
    
    switch (Theme)
    {
    case EColonyWorldTheme::Temperate:
        OutBaseTemp = 0.0f;
        OutBaseMoist = 0.0f;
        OutNoiseInfluence = 0.8f; // Высокая вариативность
        break;
    case EColonyWorldTheme::Desert:
        OutBaseTemp = 0.8f;      // Жарко
        OutBaseMoist = -0.8f;    // Сухо
        OutNoiseInfluence = 0.3f; // Мало вариативности, чтобы не было лесов
        break;
    case EColonyWorldTheme::Arctic:
        OutBaseTemp = -0.9f;     // Холодно
        OutBaseMoist = 0.0f;
        OutNoiseInfluence = 0.3f; // В основном снег
        break;
    case EColonyWorldTheme::Tropical:
        OutBaseTemp = 0.5f;      // Тепло
        OutBaseMoist = 0.8f;     // Очень влажно
        OutNoiseInfluence = 0.5f;
        break;
    case EColonyWorldTheme::Savanna:
        OutBaseTemp = 0.6f;
        OutBaseMoist = -0.2f;    // Суховато
        OutNoiseInfluence = 0.4f;
        break;
    default:
        OutBaseTemp = 0.0f; OutBaseMoist = 0.0f; OutNoiseInfluence = 1.0f;
    }
}

EColonyBiome FColonyBiomeGenerator::CalculateBiome(int32 X, int32 Y, float Height, const FColonyWorldGenerationConfig& Config, float& OutTemp, float& OutMoist)
{
    float TempNoiseOffset = 3333.0f;
    float MoistNoiseOffset = 7777.0f;

    float BaseTemp, BaseMoist, Influence;
    GetThemeModifiers(Config.WorldTheme, BaseTemp, BaseMoist, Influence);

    // 1. Шум (-1..1)
    float RawTempNoise = (FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + TempNoiseOffset, Config.NoiseFrequency * 0.5f) * 2.0f) - 1.0f;
    float RawMoistNoise = (FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + MoistNoiseOffset, Config.NoiseFrequency * 0.5f) * 2.0f) - 1.0f;

    // 2. Смешивание с темой
    // Если Influence низкий (например 0.2), то шум почти не влияет, и климат определяется базой.
    OutTemp = BaseTemp + (RawTempNoise * Influence);
    OutMoist = BaseMoist + (RawMoistNoise * Influence);

    // Клэмп
    OutTemp = FMath::Clamp(OutTemp, -1.0f, 1.0f);
    OutMoist = FMath::Clamp(OutMoist, -1.0f, 1.0f);

    return FColonyMathLibrary::GetBiomeByClimate(Height, OutTemp, OutMoist, Config.SeaLevel);
}

void FColonyBiomeGenerator::CalculateResource(int32 X, int32 Y, EColonyBiome Biome, float Temp, const FColonyWorldGenerationConfig& Config, EColonyResourceType& OutResource, uint8& OutVariant)
{
    float ResourceOffset = 10000.0f;
    float IronOffset = 20000.0f;

    OutResource = EColonyResourceType::None;
    OutVariant = 0;

    // ДЕРЕВЬЯ
    if (Biome == EColonyBiome::Forest)
    {
        float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + ResourceOffset, Config.NoiseFrequency * 5.0f);
        if (Dens > 0.35f) 
        { 
            OutResource = EColonyResourceType::Wood; 
            OutVariant = 0; // Oak
            if (Temp < -0.2f) OutVariant = 2; // Pine
            if (Config.WorldTheme == EColonyWorldTheme::Tropical) OutVariant = 0; // Palm? (Пока дуб)
        }
    }
    else if (Biome == EColonyBiome::Grass)
    {
         float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + ResourceOffset, Config.NoiseFrequency * 5.0f);
         float Threshold = (Config.WorldTheme == EColonyWorldTheme::Savanna) ? 0.8f : 0.65f; // В саванне деревья реже
         if (Dens > Threshold) 
         { 
             OutResource = EColonyResourceType::Wood; 
             OutVariant = 0; 
             if (Config.WorldTheme == EColonyWorldTheme::Savanna) OutVariant = 0; // Acacia? (Пока дуб)
         }
    }
    else if (Biome == EColonyBiome::Snow)
    {
         float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + ResourceOffset, Config.NoiseFrequency * 5.0f);
         if (Dens > 0.6f) { OutResource = EColonyResourceType::Wood; OutVariant = 2; } // Pine
    }
    else if (Biome == EColonyBiome::Sand)
    {
         // Кактусы растут только если это Пустыня (горячо), а не просто пляж
         if (Config.WorldTheme == EColonyWorldTheme::Desert || Temp > 0.4f)
         {
             float Dens = FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + ResourceOffset, Config.NoiseFrequency * 5.0f);
             if (Dens > 0.75f) { OutResource = EColonyResourceType::Wood; OutVariant = 1; } // Cactus
         }
    }

    // КАМНИ / ЖЕЛЕЗО
    if (OutResource == EColonyResourceType::None)
    {
        float RockDens = FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + ResourceOffset * 2, Config.NoiseFrequency * 4.0f);
        
        if (Biome == EColonyBiome::Mountain)
        {
            float IronDens = FColonyMathLibrary::GetNoise2D(X, Y, Config.Seed + IronOffset, Config.NoiseFrequency * 6.0f);
            if (IronDens > 0.65f) OutResource = EColonyResourceType::Iron;
            else if (RockDens > 0.3f) OutResource = EColonyResourceType::Stone;
        }
        else if (RockDens > 0.85f && Biome != EColonyBiome::Water && Biome != EColonyBiome::DeepWater)
        {
            OutResource = EColonyResourceType::Stone;
        }
    }
}
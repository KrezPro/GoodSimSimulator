#pragma once

#include "CoreMinimal.h"
#include "ColonyEnums.generated.h"

/**
 * Тематика мира.
 * Определяет глобальные настройки климата.
 */
UENUM(BlueprintType)
enum class EColonyWorldTheme : uint8
{
    Temperate   UMETA(DisplayName = "Temperate (Balanced)"),
    Desert      UMETA(DisplayName = "Desert (Hot & Dry)"),
    Arctic      UMETA(DisplayName = "Arctic (Cold)"),
    Tropical    UMETA(DisplayName = "Tropical (Hot & Wet)"),
    Savanna     UMETA(DisplayName = "Savanna (Hot & Balanced)")
};

/**
 * Типы биомов.
 */
UENUM(BlueprintType)
enum class EColonyBiome : uint8
{
	DeepWater UMETA(DisplayName = "Deep Water"),
	Water     UMETA(DisplayName = "Water"),
	Sand      UMETA(DisplayName = "Sand"),
	Grass     UMETA(DisplayName = "Grass"),
	Forest    UMETA(DisplayName = "Forest"),
	Mountain  UMETA(DisplayName = "Mountain"),
	Snow      UMETA(DisplayName = "Snow"),
	None      UMETA(DisplayName = "None")
};

/**
 * Типы ресурсов.
 */
UENUM(BlueprintType)
enum class EColonyResourceType : uint8
{
	None      UMETA(DisplayName = "None"),
	Wood      UMETA(DisplayName = "Wood"),
	Stone     UMETA(DisplayName = "Stone"),
	Iron      UMETA(DisplayName = "Iron"),
	Food      UMETA(DisplayName = "Food")
};

// ... Job и UnitState (без изменений, если они там были) ...
UENUM(BlueprintType)
enum class EColonyJob : uint8
{
	Idle, Builder, Lumberjack, Miner, Carrier, Guard
};

UENUM(BlueprintType)
enum class EColonyUnitState : uint8
{
	Idle, Working, Sleeping, Eating, Moving, Combat
};
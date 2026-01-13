#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Core/Types/ColonyEnums.h"
#include "MassEntityConfigAsset.h"
#include "ColonyUnitDefinition.generated.h"

/**
 * Конфигурация типа юнита (Раса, Профессия, Базовые статы).
 * Используется для инициализации MassEntity.
 */
UCLASS()
class GOODSIMSIMULATOR_API UColonyUnitDefinition : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "General")
	FText UnitName;

	UPROPERTY(EditAnywhere, Category = "Stats")
	float BaseHealth = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Stats")
	float BaseMoveSpeed = 400.0f;

	UPROPERTY(EditAnywhere, Category = "Stats")
	int32 BaseStrength = 10;

	// Ссылка на MassConfig (Trait config) для этого юнита
	UPROPERTY(EditAnywhere, Category = "Mass")
	UMassEntityConfigAsset* EntityConfig;
};
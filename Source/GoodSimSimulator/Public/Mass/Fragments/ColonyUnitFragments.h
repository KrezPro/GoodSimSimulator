#pragma once

#include "CoreMinimal.h"
#include "MassEntityTypes.h"
#include "Core/Types/ColonyEnums.h" // Обязательный include для видимости Enum в UHT
#include "ColonyUnitFragments.generated.h"

/**
 * Фрагмент параметров здоровья и статуса.
 */
USTRUCT()
struct GOODSIMSIMULATOR_API FColonyHealthFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float Health = 100.0f;

	UPROPERTY(EditAnywhere)
	float MaxHealth = 100.0f;

	UPROPERTY(EditAnywhere)
	bool bIsDead = false;
};

/**
 * Фрагмент потребностей.
 */
USTRUCT()
struct GOODSIMSIMULATOR_API FColonyNeedsFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float Hunger = 0.0f;

	UPROPERTY(EditAnywhere)
	float Tiredness = 0.0f;
	
	UPROPERTY(EditAnywhere)
	float Mood = 100.0f;
};

/**
 * Фрагмент работы и состояния.
 */
USTRUCT()
struct GOODSIMSIMULATOR_API FColonyWorkFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EColonyJob CurrentJob = EColonyJob::Idle;

	UPROPERTY(EditAnywhere)
	EColonyUnitState CurrentState = EColonyUnitState::Idle;

	UPROPERTY(EditAnywhere)
	FVector TargetLocation = FVector::ZeroVector;
};

/**
 * Фрагмент характеристик.
 */
USTRUCT()
struct GOODSIMSIMULATOR_API FColonyStatsFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float MoveSpeed = 300.0f;

	UPROPERTY(EditAnywhere)
	float WorkSpeed = 1.0f;

	UPROPERTY(EditAnywhere)
	int32 Strength = 10;
};
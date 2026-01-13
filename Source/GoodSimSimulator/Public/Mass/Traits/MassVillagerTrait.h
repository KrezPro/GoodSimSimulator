#pragma once

#include "CoreMinimal.h"
#include "MassEntityTraitBase.h"
#include "MassEntityTypes.h" // Добавляем базовые типы Mass
#include "MassVillagerTrait.generated.h"

class UColonyUnitDefinition; // Forward Declaration вместо include

/**
 * Трейт для сборки сущности "Житель".
 */
UCLASS(meta = (DisplayName = "Colony Villager Trait"))
class GOODSIMSIMULATOR_API UMassVillagerTrait : public UMassEntityTraitBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Config")
	UColonyUnitDefinition* UnitDefinition;

protected:
	virtual void BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const override;
};
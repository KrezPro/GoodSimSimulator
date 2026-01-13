#include "Mass/Traits/MassVillagerTrait.h"
#include "Mass/Fragments/ColonyUnitFragments.h"
#include "Data/Definitions/ColonyUnitDefinition.h" // Инклюд перенесен в CPP
#include "MassCommonFragments.h"
#include "MassMovementFragments.h"
#include "MassEntityTemplateRegistry.h"

void UMassVillagerTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
	// 1. Стандартные фрагменты
	BuildContext.AddFragment<FTransformFragment>();
	BuildContext.AddFragment<FMassVelocityFragment>();
	
	// 2. Игровые фрагменты
	FColonyHealthFragment& Health = BuildContext.AddFragment_GetRef<FColonyHealthFragment>();
	FColonyStatsFragment& Stats = BuildContext.AddFragment_GetRef<FColonyStatsFragment>();
	BuildContext.AddFragment<FColonyNeedsFragment>();
	BuildContext.AddFragment<FColonyWorkFragment>();

	// 3. Применение конфига
	if (UnitDefinition)
	{
		Health.MaxHealth = UnitDefinition->BaseHealth;
		Health.Health = UnitDefinition->BaseHealth;
		
		Stats.MoveSpeed = UnitDefinition->BaseMoveSpeed;
		Stats.Strength = UnitDefinition->BaseStrength;
	}
}
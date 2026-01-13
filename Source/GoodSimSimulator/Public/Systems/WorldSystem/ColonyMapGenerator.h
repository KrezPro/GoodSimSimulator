#pragma once

#include "CoreMinimal.h"
#include "Core/Types/ColonyStructs.h"
#include "Systems/WorldSystem/ColonyGridManager.h"
#include "Systems/Generation/Themes/ColonyThemeBase.h"

class FColonyMapGenerationTask : public FNonAbandonableTask
{
public:
	FColonyMapGenerationTask(UColonyGridManager* InGridManager, FColonyWorldGenerationConfig InConfig, UColonyThemeBase* InTheme, FSimpleDelegate InOnComplete);

	void DoWork();
	
	FORCEINLINE TStatId GetStatId() const
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(FColonyMapGenerationTask, STATGROUP_ThreadPoolAsyncTasks);
	}

private:
	UColonyGridManager* GridManager;
	FColonyWorldGenerationConfig Config;
    UColonyThemeBase* Theme; // Указатель на тему
	FSimpleDelegate OnComplete;
};

class GOODSIMSIMULATOR_API FColonyMapGenerator
{
public:
	static void StartGeneration(UColonyGridManager* GridManager, const FColonyWorldGenerationConfig& Config, UColonyThemeBase* Theme, const FSimpleDelegate& OnComplete);
};
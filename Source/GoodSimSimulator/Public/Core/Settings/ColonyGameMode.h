#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ColonyGameMode.generated.h"

/**
 * Основной режим игры. Настраивает дефолтные классы.
 */
UCLASS()
class GOODSIMSIMULATOR_API AColonyGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AColonyGameMode();
	
	virtual void StartPlay() override;
};
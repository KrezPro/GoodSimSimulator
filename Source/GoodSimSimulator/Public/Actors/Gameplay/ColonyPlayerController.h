#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ColonyPlayerController.generated.h"

/**
 * Контроллер игрока. Отвечает за инпут и UI.
 */
UCLASS()
class GOODSIMSIMULATOR_API AColonyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AColonyPlayerController();
	
	virtual void SetupInputComponent() override;

protected:
	virtual void BeginPlay() override;
};
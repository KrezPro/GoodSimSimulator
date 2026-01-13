#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Systems/WorldSystem/ColonyGridManager.h"
#include "Actors/Rendering/ColonyWorldRenderer.h"
#include "Systems/Generation/Themes/ColonyThemeBase.h" // Включаем базу тем
#include "ColonyWorldSubsystem.generated.h"

UCLASS()
class GOODSIMSIMULATOR_API UColonyWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Deinitialize() override;

	void RegenerateWorld(int32 Seed);
	
	UColonyGridManager* GetGridManager() const { return GridManager; }
    
    // Получить текущую тему (для рендерера и генератора)
    UColonyThemeBase* GetCurrentTheme() const { return CurrentTheme; }

protected:
	UPROPERTY()
	UColonyGridManager* GridManager;

	UPROPERTY()
	AColonyWorldRenderer* WorldRenderer;

    UPROPERTY()
    UColonyThemeBase* CurrentTheme;

	void OnGenerationComplete();
};
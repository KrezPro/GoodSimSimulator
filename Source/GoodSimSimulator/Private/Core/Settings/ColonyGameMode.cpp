#include "Core/Settings/ColonyGameMode.h"
#include "Actors/Gameplay/ColonyPlayerController.h"
#include "Actors/Gameplay/ColonyRTSCamera.h"
#include "Systems/WorldSystem/ColonyWorldSubsystem.h"

AColonyGameMode::AColonyGameMode()
{
	// Устанавливаем классы по умолчанию через C++
	PlayerControllerClass = AColonyPlayerController::StaticClass();
	DefaultPawnClass = AColonyRTSCamera::StaticClass();
	
	// HUDClass будет добавлен позже
}

void AColonyGameMode::StartPlay()
{
	Super::StartPlay();
	
	// Убедимся, что мир генерируется при старте
	if (UWorld* World = GetWorld())
	{
		// Сабсистема сама инициализируется, но здесь можно добавить логику старта сессии
		UE_LOG(LogTemp, Log, TEXT("ColonyGameMode Started."));
	}
}
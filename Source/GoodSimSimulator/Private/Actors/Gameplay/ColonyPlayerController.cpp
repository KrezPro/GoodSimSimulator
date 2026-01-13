#include "Actors/Gameplay/ColonyPlayerController.h"

AColonyPlayerController::AColonyPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
}

void AColonyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	// Установка Input Mode Game and UI
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AColonyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	// Биндинги выполняются в Pawn, здесь можно добавить глобальные меню (ESC)
}
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ColonyRTSCamera.generated.h"

class UCameraComponent;
class USpringArmComponent;
class USphereComponent;

/**
 * RTS Камера. Перемещение WASD/Mouse, Зум колесиком.
 */
UCLASS()
class GOODSIMSIMULATOR_API AColonyRTSCamera : public APawn
{
	GENERATED_BODY()

public:
	AColonyRTSCamera();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Функции управления
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Zoom(float Value);

protected:
	virtual void BeginPlay() override;

	// Ограничение камеры размерами мира
	void ClampCameraLocation();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USphereComponent* CollisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComponent;

	// Параметры
	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float MoveSpeed;

	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float ZoomSpeed;

	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float MinZoom;

	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float MaxZoom;
	
	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float MapLimitPadding; // Отступ от краев карты

	// Текущий зум
	float TargetArmLength;
};
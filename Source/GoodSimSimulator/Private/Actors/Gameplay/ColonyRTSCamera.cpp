#include "Actors/Gameplay/ColonyRTSCamera.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "Systems/WorldSystem/ColonyWorldSubsystem.h"
#include "Core/Types/ColonyMathLibrary.h"

AColonyRTSCamera::AColonyRTSCamera()
{
	PrimaryActorTick.bCanEverTick = true;

	// Коллизия
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComponent->InitSphereRadius(32.0f);
	CollisionComponent->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	RootComponent = CollisionComponent;

	// Штатив
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->SetRelativeRotation(FRotator(-45.f, 0.f, 0.f)); // Изометрия
	SpringArmComponent->TargetArmLength = 2000.0f;
	SpringArmComponent->bDoCollisionTest = false; 
	SpringArmComponent->bEnableCameraLag = true;
	SpringArmComponent->CameraLagSpeed = 10.0f;

	// Камера
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);

	// Дефолты
	MoveSpeed = 2000.0f;
	ZoomSpeed = 100.0f;
	MinZoom = 300.0f;
	MaxZoom = 5000.0f;
	MapLimitPadding = 2000.0f;
	TargetArmLength = 2000.0f;
}

void AColonyRTSCamera::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorLocation(FVector(6400.0f, 6400.0f, 500.0f));
	TargetArmLength = SpringArmComponent->TargetArmLength;
}

void AColonyRTSCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	SpringArmComponent->TargetArmLength = FMath::FInterpTo(SpringArmComponent->TargetArmLength, TargetArmLength, DeltaTime, 5.0f);

	ClampCameraLocation();
}

void AColonyRTSCamera::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Биндим оси (важно, чтобы имена совпадали с DefaultInput.ini)
	PlayerInputComponent->BindAxis("MoveForward", this, &AColonyRTSCamera::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AColonyRTSCamera::MoveRight);
	PlayerInputComponent->BindAxis("MouseWheelAxis", this, &AColonyRTSCamera::Zoom);
}

void AColonyRTSCamera::MoveForward(float Value)
{
	if (Value != 0.0f)
	{
		FVector Direction = FVector::ForwardVector;
		AddActorWorldOffset(Direction * Value * MoveSpeed * GetWorld()->GetDeltaSeconds());
        
        // Лог для отладки
        // UE_LOG(LogTemp, Verbose, TEXT("Input MoveForward: %f"), Value);
	}
}

void AColonyRTSCamera::MoveRight(float Value)
{
	if (Value != 0.0f)
	{
		FVector Direction = FVector::RightVector;
		AddActorWorldOffset(Direction * Value * MoveSpeed * GetWorld()->GetDeltaSeconds());
	}
}

void AColonyRTSCamera::Zoom(float Value)
{
	if (Value != 0.0f)
	{
		TargetArmLength = FMath::Clamp(TargetArmLength + (Value * -ZoomSpeed), MinZoom, MaxZoom);
        // Лог для отладки
        UE_LOG(LogTemp, Verbose, TEXT("Input Zoom: %f, NewLength: %f"), Value, TargetArmLength);
	}
}

void AColonyRTSCamera::ClampCameraLocation()
{
	if (UColonyWorldSubsystem* WorldSys = GetWorld()->GetSubsystem<UColonyWorldSubsystem>())
	{
		if (UColonyGridManager* Grid = WorldSys->GetGridManager())
		{
			float WorldSize = Grid->GetMapSize() * FColonyMathLibrary::TileSize;
			FVector Loc = GetActorLocation();
			
			Loc.X = FMath::Clamp(Loc.X, -MapLimitPadding, WorldSize + MapLimitPadding);
			Loc.Y = FMath::Clamp(Loc.Y, -MapLimitPadding, WorldSize + MapLimitPadding);
			
			SetActorLocation(Loc);
		}
	}
}
#include "Systems/WorldSystem/ColonyWorldSubsystem.h"
#include "Systems/WorldSystem/ColonyMapGenerator.h"

// Подключаем наши новые отдельные файлы тем
#include "Systems/Generation/Themes/ColonyTheme_Temperate.h"
#include "Systems/Generation/Themes/ColonyTheme_Desert.h"
#include "Systems/Generation/Themes/ColonyTheme_Arctic.h"
#include "Systems/Generation/Themes/ColonyTheme_Tropical.h"

#include "Actors/Gameplay/ColonyRTSCamera.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"

void UColonyWorldSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	GridManager = NewObject<UColonyGridManager>(this);
	
	TArray<AActor*> Lights;
	UGameplayStatics::GetAllActorsOfClass(&InWorld, ADirectionalLight::StaticClass(), Lights);
	if (Lights.Num() == 0)
	{
		FActorSpawnParameters LightSpawnParams;
		ADirectionalLight* Sun = InWorld.SpawnActor<ADirectionalLight>(ADirectionalLight::StaticClass(), FVector(0,0,1000), FRotator(-50.0f, -30.0f, 0.0f), LightSpawnParams);
		if (Sun)
		{
			Sun->GetLightComponent()->SetIntensity(4.0f); 
			Sun->GetLightComponent()->SetMobility(EComponentMobility::Movable);
			Sun->GetLightComponent()->SetCastShadows(true);
		}

        ASkyLight* Sky = InWorld.SpawnActor<ASkyLight>(ASkyLight::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, LightSpawnParams);
        if (Sky)
        {
             Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
             Sky->GetLightComponent()->SetIntensity(1.0f);
        }
	}

	AActor* FoundActor = UGameplayStatics::GetActorOfClass(&InWorld, AColonyWorldRenderer::StaticClass());
	WorldRenderer = Cast<AColonyWorldRenderer>(FoundActor);
	
	if (!WorldRenderer)
	{
		FActorSpawnParameters SpawnParams;
		WorldRenderer = InWorld.SpawnActor<AColonyWorldRenderer>(AColonyWorldRenderer::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	}

    int32 RandomSeed = FMath::Rand();
    RegenerateWorld(RandomSeed);
}

void UColonyWorldSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UColonyWorldSubsystem::RegenerateWorld(int32 Seed)
{
	FColonyWorldGenerationConfig Config;
	Config.Seed = Seed;
	Config.MapSize = 64; 
	Config.NoiseFrequency = 0.05f;

    // ВЫБОР СЛУЧАЙНОЙ ТЕМЫ
    FRandomStream Stream(Seed);
    int32 ThemeIndex = Stream.RandRange(0, 3); // 0-3
    Config.WorldTheme = (EColonyWorldTheme)ThemeIndex;

    // Инстанцируем конкретную тему из отдельного файла
    switch(Config.WorldTheme)
    {
        case EColonyWorldTheme::Desert:   CurrentTheme = NewObject<UColonyTheme_Desert>(this); break;
        case EColonyWorldTheme::Arctic:   CurrentTheme = NewObject<UColonyTheme_Arctic>(this); break;
        case EColonyWorldTheme::Tropical: CurrentTheme = NewObject<UColonyTheme_Tropical>(this); break;
        default:                          CurrentTheme = NewObject<UColonyTheme_Temperate>(this); break;
    }

    const UEnum* ThemeEnum = StaticEnum<EColonyWorldTheme>();
    FString ThemeName = ThemeEnum->GetNameStringByValue((int64)Config.WorldTheme);

    UE_LOG(LogTemp, Warning, TEXT("Generating World Seed: %d | Theme: %s"), Seed, *ThemeName);

	FSimpleDelegate Delegate = FSimpleDelegate::CreateUObject(this, &UColonyWorldSubsystem::OnGenerationComplete);
	FColonyMapGenerator::StartGeneration(GridManager, Config, CurrentTheme, Delegate);
}

void UColonyWorldSubsystem::OnGenerationComplete()
{
	UE_LOG(LogTemp, Log, TEXT("Map Generation Complete!"));
	if (WorldRenderer && GridManager)
	{
		WorldRenderer->RenderWorld(GridManager->GetRawData(), CurrentTheme);
        
        FVector StartLoc = GridManager->GetStartLocation();
        if (!StartLoc.IsZero())
        {
            APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
            if (PlayerPawn)
            {
                PlayerPawn->SetActorLocation(StartLoc);
            }
        }
	}
}
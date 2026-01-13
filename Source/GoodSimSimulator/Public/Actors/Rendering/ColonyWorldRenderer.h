#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Core/Types/ColonyStructs.h"
#include "Systems/Generation/Themes/ColonyThemeBase.h"
#include "ColonyWorldRenderer.generated.h"

UCLASS()
class GOODSIMSIMULATOR_API AColonyWorldRenderer : public AActor
{
	GENERATED_BODY()
	
public:	
	AColonyWorldRenderer();

	// Теперь принимаем Тему для цветов
	void RenderWorld(const TArray<FColonyTileData>& WorldData, UColonyThemeBase* InTheme);

private:
	UPROPERTY()
	TMap<EColonyBiome, UHierarchicalInstancedStaticMeshComponent*> BiomeHISMComponents;
    
    UPROPERTY()
    TMap<int32, UHierarchicalInstancedStaticMeshComponent*> ResourceHISMComponents;
	
	UPROPERTY()
	UStaticMesh* DefaultCubeMesh;
    UPROPERTY()
    UStaticMesh* DefaultTreeMesh; 
    UPROPERTY()
    UStaticMesh* DefaultRockMesh; 

    UPROPERTY()
    UMaterialInterface* DefaultMaterial;

    UPROPERTY()
    UColonyThemeBase* CurrentTheme;

	void ClearInstances();
	UHierarchicalInstancedStaticMeshComponent* GetOrCreateBiomeHISM(EColonyBiome Biome);
    UHierarchicalInstancedStaticMeshComponent* GetOrCreateResourceHISM(EColonyResourceType Resource, uint8 Variant);
};
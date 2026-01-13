#include "Actors/Rendering/ColonyWorldRenderer.h"
#include "Core/Types/ColonyMathLibrary.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"

AColonyWorldRenderer::AColonyWorldRenderer()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshFinder.Succeeded()) DefaultCubeMesh = CubeMeshFinder.Object;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMeshFinder(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (ConeMeshFinder.Succeeded()) DefaultTreeMesh = ConeMeshFinder.Object;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMeshFinder(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMeshFinder.Succeeded()) DefaultRockMesh = SphereMeshFinder.Object;

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> DefMatFinder(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (DefMatFinder.Succeeded()) DefaultMaterial = DefMatFinder.Object;
}

void AColonyWorldRenderer::RenderWorld(const TArray<FColonyTileData>& WorldData, UColonyThemeBase* InTheme)
{
    CurrentTheme = InTheme; // Сохраняем тему для использования в GetOrCreate
	ClearInstances();
	if (!DefaultCubeMesh) return;

	for (const FColonyTileData& Tile : WorldData)
	{
		if (Tile.BiomeType == EColonyBiome::DeepWater) continue;

        FVector Location = FColonyMathLibrary::GridToWorld(Tile.Coordinates, Tile.HeightValue);

        // 1. Земля
		UHierarchicalInstancedStaticMeshComponent* BiomeHISM = GetOrCreateBiomeHISM(Tile.BiomeType);
		if (BiomeHISM)
		{
            FVector BlockLocation = Location;
            BlockLocation.Z -= 400.0f; 
            FTransform Transform(FRotator::ZeroRotator, BlockLocation, FVector(2.0f, 2.0f, 8.0f)); 
            
            if (Tile.bIsRiver && Tile.BiomeType != EColonyBiome::Water)
            {
                UHierarchicalInstancedStaticMeshComponent* WaterHISM = GetOrCreateBiomeHISM(EColonyBiome::Water);
                FVector WaterLoc = Location;
                WaterLoc.Z -= 410.0f; 
                FTransform WaterTrans(FRotator::ZeroRotator, WaterLoc, FVector(2.0f, 2.0f, 8.0f));
                if (WaterHISM) WaterHISM->AddInstance(WaterTrans);
            }
            else
            {
                BiomeHISM->AddInstance(Transform);
            }
		}

        // 2. Ресурсы
        if (Tile.ResourceType != EColonyResourceType::None && !Tile.bIsRiver)
        {
            UHierarchicalInstancedStaticMeshComponent* ResHISM = GetOrCreateResourceHISM(Tile.ResourceType, Tile.ResourceVariant);
            if (ResHISM)
            {
                FVector ResLocation = Location + FVector(0, 0, 50.0f);
                FVector ResScale(1.0f);
                
                // Скейл зависит от меша (куб/конус/сфера)
                int32 MeshID = 2; // Default
                if (CurrentTheme) MeshID = CurrentTheme->GetResourceMeshID(Tile.ResourceType, Tile.ResourceVariant);
                
                if (MeshID == 0) { ResScale = FVector(0.5f, 0.5f, 2.0f); ResLocation.Z += 50.f; } // Cactus/Cube
                else if (MeshID == 1) ResScale = FVector(1.2f, 1.2f, 2.5f); // Tree/Cone
                else ResScale = FVector(1.5f); // Stone/Sphere

                FRotator Rot(0, FMath::RandRange(0.0f, 360.0f), 0);
                FTransform ResTransform(Rot, ResLocation, ResScale);
                ResHISM->AddInstance(ResTransform);
            }
        }
	}
}

void AColonyWorldRenderer::ClearInstances()
{
	for (auto& Pair : BiomeHISMComponents)
	{
		if (Pair.Value) Pair.Value->ClearInstances();
	}
    for (auto& Pair : ResourceHISMComponents)
	{
		if (Pair.Value) Pair.Value->ClearInstances();
	}
}

UHierarchicalInstancedStaticMeshComponent* AColonyWorldRenderer::GetOrCreateBiomeHISM(EColonyBiome Biome)
{
	if (BiomeHISMComponents.Contains(Biome)) return BiomeHISMComponents[Biome];

	FString Name = FString::Printf(TEXT("HISM_Biome_%d"), (int32)Biome);
	auto* NewHISM = NewObject<UHierarchicalInstancedStaticMeshComponent>(this, FName(*Name));
	NewHISM->RegisterComponent();
	NewHISM->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	NewHISM->SetStaticMesh(DefaultCubeMesh);
    
    if (DefaultMaterial)
    {
        UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(DefaultMaterial, NewHISM);
        if (DynMat)
        {
            FLinearColor Color = FLinearColor::Gray;
            if (CurrentTheme) Color = CurrentTheme->GetBiomeColor(Biome);
            
            DynMat->SetVectorParameterValue(FName("Color"), Color); 
            DynMat->SetVectorParameterValue(FName("BaseColor"), Color); 
            NewHISM->SetMaterial(0, DynMat);
        }
    }
	NewHISM->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BiomeHISMComponents.Add(Biome, NewHISM);
	return NewHISM;
}

UHierarchicalInstancedStaticMeshComponent* AColonyWorldRenderer::GetOrCreateResourceHISM(EColonyResourceType Resource, uint8 Variant)
{
    int32 Key = (int32)Resource * 100 + Variant;
    if (ResourceHISMComponents.Contains(Key)) return ResourceHISMComponents[Key];

    UStaticMesh* Mesh = nullptr;
    int32 MeshID = 2; 
    if (CurrentTheme) MeshID = CurrentTheme->GetResourceMeshID(Resource, Variant);

    if (MeshID == 0) Mesh = DefaultCubeMesh;
    else if (MeshID == 1) Mesh = DefaultTreeMesh;
    else Mesh = DefaultRockMesh;

    FString Name = FString::Printf(TEXT("HISM_Res_%d_Var_%d"), (int32)Resource, Variant);
	auto* NewHISM = NewObject<UHierarchicalInstancedStaticMeshComponent>(this, FName(*Name));
	NewHISM->RegisterComponent();
	NewHISM->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
    if (Mesh) NewHISM->SetStaticMesh(Mesh);

    if (DefaultMaterial)
    {
        UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(DefaultMaterial, NewHISM);
        if (DynMat)
        {
            FLinearColor Color = FLinearColor::White;
            if (CurrentTheme) Color = CurrentTheme->GetResourceColor(Resource, Variant);

            DynMat->SetVectorParameterValue(FName("Color"), Color); 
            DynMat->SetVectorParameterValue(FName("BaseColor"), Color); 
            NewHISM->SetMaterial(0, DynMat);
        }
    }
    NewHISM->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ResourceHISMComponents.Add(Key, NewHISM);
    return NewHISM;
}
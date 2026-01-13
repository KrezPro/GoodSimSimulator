#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Core/Types/ColonyStructs.h"
#include "ColonyGridManager.generated.h"

/**
 * Хранит данные о мире в одномерном массиве для быстрого доступа.
 */
UCLASS()
class GOODSIMSIMULATOR_API UColonyGridManager : public UObject
{
	GENERATED_BODY()

public:
	void InitializeGrid(int32 Size);
	void SetTileData(const FIntVector2& Coords, const FColonyTileData& Data);
	bool GetTileData(const FIntVector2& Coords, FColonyTileData& OutData) const;

	const TArray<FColonyTileData>& GetRawData() const { return GridData; }
	int32 GetMapSize() const { return MapSize; }

    // Точка старта игрока
    void SetStartLocation(const FVector& Location) { StartLocation = Location; }
    FVector GetStartLocation() const { return StartLocation; }

private:
	int32 GetIndex(const FIntVector2& Coords) const;
	bool IsValidCoord(const FIntVector2& Coords) const;

	UPROPERTY()
	TArray<FColonyTileData> GridData;

	int32 MapSize;

    UPROPERTY()
    FVector StartLocation;
};
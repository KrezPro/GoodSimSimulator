#include "Systems/WorldSystem/ColonyGridManager.h"

void UColonyGridManager::InitializeGrid(int32 Size)
{
	MapSize = Size;
	GridData.Empty();
	GridData.SetNum(MapSize * MapSize);
    StartLocation = FVector::ZeroVector;
}

void UColonyGridManager::SetTileData(const FIntVector2& Coords, const FColonyTileData& Data)
{
	if (IsValidCoord(Coords))
	{
		GridData[GetIndex(Coords)] = Data;
	}
}

bool UColonyGridManager::GetTileData(const FIntVector2& Coords, FColonyTileData& OutData) const
{
	if (IsValidCoord(Coords))
	{
		OutData = GridData[GetIndex(Coords)];
		return true;
	}
	return false;
}

int32 UColonyGridManager::GetIndex(const FIntVector2& Coords) const
{
	return Coords.Y * MapSize + Coords.X;
}

bool UColonyGridManager::IsValidCoord(const FIntVector2& Coords) const
{
	return Coords.X >= 0 && Coords.X < MapSize && Coords.Y >= 0 && Coords.Y < MapSize;
}
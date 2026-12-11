// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGAIController.h"
#include "KnucklebonesDiceGame/Core/KDGTurnManager.h"

int32 AKDGAIController::ChooseColumn(int32 AIDiceNumber)
{
	if (!IsValid(TurnManager) || AIDiceNumber < 1 || AIDiceNumber > 6)
	{
		return INDEX_NONE;
	}

	//Get player most same dice number so that can destroy it the most
	const int32 AttackColumn = GetMostSameNumberColumnIndex(AIDiceNumber, true);
	if (AttackColumn != INDEX_NONE)
	{
		return AttackColumn;
	}

	//Get AI itself most same number column to get more score
	const int32 ComboColumn = GetMostSameNumberColumnIndex(AIDiceNumber, false);
	if (ComboColumn != INDEX_NONE)
	{
		return ComboColumn;
	}

	return GetAvailableColumnIndex();
	
	
	// can eliminate opponent
	// can put same number in column
	// random put
}

void AKDGAIController::SetTurnManager(AKDGTurnManager* TurnManagerRef)
{
	TurnManager = TurnManagerRef;
}

int32 AKDGAIController::GetMostSameNumberColumnIndex(int32 AIDiceNumber, bool bIsPlayer)
{
	if (!IsValid(TurnManager))
	{
		return INDEX_NONE;
	}

	constexpr int32 ColumnCount = 3;
	constexpr int32 ColumnCapacity = 3;

	const TArray<FKDGColumnData> ColumnDatas = TurnManager->GetColumnDatas();

	int32 MostSameNumberColumnIndex = INDEX_NONE;
	int32 HighestMatchCount = 0;

	for (int32 ColumnIndex = 0; ColumnIndex < ColumnCount; ++ColumnIndex)
	{
		int32 MatchCount = 0;
		int32 AIOccupiedCount = 0;

		for (const FKDGColumnData& Data : ColumnDatas)
		{
			if (Data.ColumnIndex != ColumnIndex)
			{
				continue;
			}

			// Placement must fit on the AI's own board.
			if (!Data.bIsPlayer)
			{
				++AIOccupiedCount;
			}

			// Count matches on the side being evaluated.
			if (Data.bIsPlayer == bIsPlayer && Data.DiceValue == AIDiceNumber)
			{
				++MatchCount;
			}
		}

		if (AIOccupiedCount >= ColumnCapacity)
		{
			continue;
		}

		if (MatchCount > HighestMatchCount)
		{
			HighestMatchCount = MatchCount;
			MostSameNumberColumnIndex = ColumnIndex;
		}
	}

	return MostSameNumberColumnIndex;
}

int32 AKDGAIController::GetAvailableColumnIndex()
{
	if (!IsValid(TurnManager))
	{
		return INDEX_NONE;
	}

	constexpr int32 ColumnCount = 3;
	constexpr int32 ColumnCapacity = 3;

	const TArray<FKDGColumnData> ColumnDatas = TurnManager->GetColumnDatas();

	TArray<int32> AvailableColumns;

	for (int32 ColumnIndex = 0; ColumnIndex < ColumnCount; ++ColumnIndex)
	{
		int32 OccupiedCount = 0;

		for (const FKDGColumnData& Data : ColumnDatas)
		{
			if (!Data.bIsPlayer && Data.ColumnIndex == ColumnIndex)
			{
				++OccupiedCount;
			}
		}

		if (OccupiedCount < ColumnCapacity)
		{
			AvailableColumns.Add(ColumnIndex);
		}
	}

	if (AvailableColumns.IsEmpty())
	{
		return INDEX_NONE;
	}

	const int32 RandomIndex = FMath::RandRange(0, AvailableColumns.Num() - 1);

	return AvailableColumns[RandomIndex];
}

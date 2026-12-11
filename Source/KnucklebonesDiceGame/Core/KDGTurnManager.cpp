// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGTurnManager.h"

#include "KnucklebonesDiceGame/Characters/KDGAIController.h"

// Sets default values
AKDGTurnManager::AKDGTurnManager()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AKDGTurnManager::SetAIController(AKDGAIController* InAIController)
{
	AIController = InAIController;
}

void AKDGTurnManager::RollPlayerDice()
{
	PlayerDiceNumber = FMath::RandRange(1, 6);
	OnDiceNumbersChanged.Broadcast(PlayerDiceNumber, AIDiceNumber);
}

void AKDGTurnManager::RollAIDice()
{
	AIDiceNumber = FMath::RandRange(1, 6);
	OnDiceNumbersChanged.Broadcast(PlayerDiceNumber, AIDiceNumber);
}

void AKDGTurnManager::HandlePlayerColumnSelected(int32 ColumnIndex)
{
	if (bMatchFinished || !bIsPlayerTurn)
	{
		return;
	}

	if (!IsValid(AIController))
	{
		UE_LOG(LogTemp, Error, TEXT("AI controller is missing."));
		return;
	}

	if (!TryAddDiceData(ColumnIndex))
	{
		return;
	}

	ResolveSelectedColumn(ColumnIndex);
	CheckMatchFinished();
	RefreshBoard();

	if (!bMatchFinished)
	{
		SwitchTurn();
	}
}

void AKDGTurnManager::RestartGame()
{
	if (!IsValid(AIController))
	{
		UE_LOG(LogTemp, Error, TEXT("Cannot restart: AI controller is missing."));
		return;
	}

	ColumnDatas.Empty();

	bMatchFinished = false;
	bIsPlayerTurn = true;

	PlayerDiceNumber = 0;
	AIDiceNumber = 0;

	// Clears placed dice, resets scores, and hides the old result.
	RefreshBoard();

	// Updates the player die and clears the AI die display.
	RollPlayerDice();
}

void AKDGTurnManager::RefreshBoard()
{
	TArray<int32> PlayerColumnScores;
	TArray<int32> AIColumnScores;

	int32 PlayerTotalScore = 0;
	int32 AITotalScore = 0;

	for (int32 ColumnIndex = 0; ColumnIndex < 3; ++ColumnIndex)
	{
		NotifyColumnUpdated(true, ColumnIndex);
		NotifyColumnUpdated(false, ColumnIndex);

		const int32 PlayerScore = CalculateColumnScore(true, ColumnIndex);

		const int32 AIScore = CalculateColumnScore(false, ColumnIndex);

		PlayerColumnScores.Add(PlayerScore);
		AIColumnScores.Add(AIScore);

		PlayerTotalScore += PlayerScore;
		AITotalScore += AIScore;
	}

	OnScoresUpdated.Broadcast(PlayerColumnScores, AIColumnScores, PlayerTotalScore, AITotalScore, bMatchFinished);
}

bool AKDGTurnManager::CheckMatchFinished()
{
	int32 PlayerDiceCount = 0;
	int32 AIDiceCount = 0;

	for (const FKDGColumnData& Data : ColumnDatas)
	{
		if (Data.bIsPlayer)
		{
			++PlayerDiceCount;
		}
		else
		{
			++AIDiceCount;
		}
	}

	bMatchFinished = PlayerDiceCount >= 9 || AIDiceCount >= 9;

	return bMatchFinished;
}

bool AKDGTurnManager::CheckSelectedColumn(int32 ColumnIndex)
{
	if (ColumnIndex < 0 || ColumnIndex >= 3)
	{
		return false;
	}
	
	int32 SlotOccupiedCounter = 0;
	for (FKDGColumnData ColumnInfo : ColumnDatas)
	{
		if (ColumnInfo.ColumnIndex != ColumnIndex)
		{
			continue;
		}
		
		if (ColumnInfo.bIsPlayer == bIsPlayerTurn)
		{
			SlotOccupiedCounter++;
		}
	}
	
	if (SlotOccupiedCounter < 3)
	{
		return true;
	}
	
	return false;
}

void AKDGTurnManager::ResolveSelectedColumn(int32 ColumnIndex)
{
	const bool bActingPlayer = bIsPlayerTurn;

	const int32 PlacedDiceValue = bActingPlayer ? PlayerDiceNumber : AIDiceNumber;

	ColumnDatas.RemoveAll(
		[bActingPlayer, ColumnIndex, PlacedDiceValue](const FKDGColumnData& Data)
		{
			return Data.bIsPlayer != bActingPlayer && Data.ColumnIndex == ColumnIndex && Data.DiceValue == PlacedDiceValue;
		});
}

bool AKDGTurnManager::TryAddDiceData(int32 ColumnIndex)
{
	if (bMatchFinished)
	{
		return false;
	}

	const int32 DiceValue = bIsPlayerTurn ? PlayerDiceNumber : AIDiceNumber;
	
	if (DiceValue < 1 || DiceValue > 6)
	{
		return false;
	}

	if (!CheckSelectedColumn(ColumnIndex))
	{
		return false;
	}

	FKDGColumnData NewData;
	NewData.bIsPlayer = bIsPlayerTurn;
	NewData.ColumnIndex = ColumnIndex;
	NewData.DiceValue = DiceValue;

	ColumnDatas.Add(NewData);

	return true;
}

void AKDGTurnManager::SwitchTurn()
{
	if (bMatchFinished || !bIsPlayerTurn)
	{
		return;
	}

	if (!IsValid(AIController))
	{
		UE_LOG(LogTemp, Error, TEXT("AI controller is missing."));
		return;
	}

	bIsPlayerTurn = false;
	RollAIDice();

	const int32 ChosenColumn = AIController->ChooseColumn(AIDiceNumber);

	if (ChosenColumn == INDEX_NONE || !TryAddDiceData(ChosenColumn))
	{
		UE_LOG(LogTemp, Error, TEXT("AI could not make a legal move. Restart the match."));

		// Keep player input blocked rather than pretending that an AI failure is a valid match result.
		return;
	}

	ResolveSelectedColumn(ChosenColumn);
	CheckMatchFinished();
	RefreshBoard();

	if (bMatchFinished)
	{
		return;
	}

	bIsPlayerTurn = true;
	RollPlayerDice();
}

void AKDGTurnManager::NotifyColumnUpdated(bool bForPlayer, int32 ColumnIndex)
{
	TArray<int32> Values;

	for (const FKDGColumnData& Data : ColumnDatas)
	{
		if (Data.bIsPlayer == bForPlayer && Data.ColumnIndex == ColumnIndex)
		{
			Values.Add(Data.DiceValue);
		}
	}

	OnColumnUpdated.Broadcast(bForPlayer, ColumnIndex, Values);
}

int32 AKDGTurnManager::CalculateColumnScore(bool bForPlayer, int32 ColumnIndex) const
{
	int32 ValueCounts[7] = {}; // Index 0 is unused; valid dice values are 1–6.

	for (const FKDGColumnData& Data : ColumnDatas)
	{
		if (Data.bIsPlayer != bForPlayer || Data.ColumnIndex != ColumnIndex)
		{
			continue;
		}

		if (Data.DiceValue >= 1 && Data.DiceValue <= 6)
		{
			++ValueCounts[Data.DiceValue];
		}
	}

	int32 Score = 0;

	for (int32 Value = 1; Value <= 6; ++Value)
	{
		const int32 Count = ValueCounts[Value];
		Score += Value * Count * Count;
	}

	return Score;
}


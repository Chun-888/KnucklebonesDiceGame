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
	/*if (!bIsPlayerTurn)
	{
		return;
	}
	
	if (!TryAddDiceData(ColumnIndex))
	{
		return;
	}
	
	ResolveSelectedColumn(ColumnIndex);
	
	// Refresh both sides because this move can change both columns.
	NotifyColumnUpdated(true, ColumnIndex);
	NotifyColumnUpdated(false, ColumnIndex);
	
	UE_LOG(LogTemp, Display, TEXT("Clicked column index: %d"), ColumnIndex);*/
	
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

	NotifyColumnUpdated(true, ColumnIndex);

	if (CheckMatchFinished())
	{
		return;
	}

	SwitchTurn();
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

	for (int32 ColumnIndex = 0; ColumnIndex < 3; ++ColumnIndex)
	{
		NotifyColumnUpdated(true, ColumnIndex);
		NotifyColumnUpdated(false, ColumnIndex);
	}

	// Broadcasts the new player roll and clears the AI roll display.
	RollPlayerDice();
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

	bMatchFinished = PlayerDiceCount >= 9 && AIDiceCount >= 9;

	if (bMatchFinished)
	{
		UE_LOG(LogTemp, Display, TEXT("Match finished. Restart to play again."));
	}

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
	for (FKDGColumnData ColumnInfo : ColumnDatas)
	{
		if (ColumnInfo.ColumnIndex != ColumnIndex)
		{
			continue;
		}
		
		// is player turn, check for enemy column
		if (bIsPlayerTurn && ColumnInfo.bIsPlayer != bIsPlayerTurn)
		{
			//Destroy if same dice number
			if (ColumnInfo.DiceValue == PlayerDiceNumber)
			{
				//DestroyDice();
			}
		}
		// is enemy turn, check for player column
		else if (!bIsPlayerTurn && ColumnInfo.bIsPlayer == bIsPlayerTurn)
		{
			//Destroy if same dice number
			if (ColumnInfo.DiceValue == AIDiceNumber)
			{
				//DestroyDice();
			}
		}
	}
	
	//Calculate score
}

bool AKDGTurnManager::TryAddDiceData(int32 ColumnIndex)
{
	const int32 DiceValue = bIsPlayerTurn ? PlayerDiceNumber : AIDiceNumber;

	if (DiceValue < 1 || DiceValue > 6)
	{
		return false;
	}
	
	if (!CheckSelectedColumn(ColumnIndex))
	{
		return false;
	}
	
	if (bIsPlayerTurn)
	{
		ColumnData.bIsPlayer = true;
		ColumnData.ColumnIndex = ColumnIndex;
		ColumnData.DiceValue = PlayerDiceNumber;
	}
	else
	{
		ColumnData.bIsPlayer = false;
		ColumnData.ColumnIndex = ColumnIndex;
		ColumnData.DiceValue = AIDiceNumber;
	}
	
	ColumnDatas.Add(ColumnData);
	
	return true;
}

void AKDGTurnManager::SwitchTurn()
{
	/*if (bIsPlayerTurn)
	{
		int32 ChosenColumn = AIController->ChooseColumn(AIDiceNumber);
		if (ChosenColumn == INDEX_NONE)
		{
			return;
		}
		
		bIsPlayerTurn = false;
		NotifyColumnUpdated(bIsPlayerTurn, ChosenColumn);
	}
	else
	{
		//Player.EnableClickColumn;
		bIsPlayerTurn = true;
	}*/
	
	
	if (bMatchFinished || !bIsPlayerTurn)
	{
		return;
	}

	if (!IsValid(AIController))
	{
		UE_LOG(LogTemp, Error, TEXT("AI controller is missing."));
		bMatchFinished = true;
		return;
	}

	// Start the AI turn before adding its die.
	bIsPlayerTurn = false;
	RollAIDice();

	const int32 ChosenColumn =
		AIController->ChooseColumn(AIDiceNumber);

	if (ChosenColumn == INDEX_NONE ||
		!TryAddDiceData(ChosenColumn))
	{
		UE_LOG(LogTemp, Error, TEXT("AI could not make a legal move."));
		bMatchFinished = true;
		return;
	}

	NotifyColumnUpdated(false, ChosenColumn);

	if (CheckMatchFinished())
	{
		return;
	}

	// Start the next player turn.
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


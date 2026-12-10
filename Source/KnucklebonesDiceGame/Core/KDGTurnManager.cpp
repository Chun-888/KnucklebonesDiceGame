// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGTurnManager.h"

// Sets default values
AKDGTurnManager::AKDGTurnManager()
{
	PrimaryActorTick.bCanEverTick = false;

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
	RollPlayerDice();
	UE_LOG(LogTemp, Display, TEXT("Clicked column index: %d"), ColumnIndex);
}


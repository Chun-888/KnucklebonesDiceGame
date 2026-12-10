// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGameMode.h"
#include "EngineUtils.h"
#include "KDGTurnManager.h"

void AKDGGameMode::InitGameState()
{
	Super::InitGameState();
	
	for (TActorIterator<AKDGTurnManager> It(GetWorld()); It; ++It)
	{
		TurnManager = *It;
		break;
	}
	
	if (!IsValid(TurnManager))
	{
		TurnManager = GetWorld()->SpawnActor<AKDGTurnManager>();
	}

	if (IsValid(TurnManager))
	{
		TurnManager->RollPlayerDice();
		TurnManager->RollAIDice();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create the turn manager."));
	}
}

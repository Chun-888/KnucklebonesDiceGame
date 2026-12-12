// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGameMode.h"
#include "EngineUtils.h"
#include "KDGTurnManager.h"
#include "KnucklebonesDiceGame/Characters/KDGAIController.h"
#include "KnucklebonesDiceGame/Characters/KDGAIPawn.h"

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

void AKDGGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsValid(TurnManager))
	{
		return;
	}
	
	for (TActorIterator<AKDGAIPawn> It(GetWorld()); It; ++It)
	{
		AKDGAIController* Controller = Cast<AKDGAIController>(It->GetController());

		if (IsValid(Controller))
		{
			TurnManager->SetAIController(Controller);
			Controller->SetTurnManager(TurnManager);
			return;
		}
	}
	
	UE_LOG(LogTemp, Error, TEXT("No possessed AI pawn found."));
}

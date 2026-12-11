// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGMainHUD.h"

#include "KDGGameBoardWidget.h"
#include "KnucklebonesDiceGame/Core/KDGGameMode.h"
#include "KnucklebonesDiceGame/Core/KDGTurnManager.h"

void AKDGMainHUD::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsValid(GameBoardWidget))
	{
		return;
	}
	
	APlayerController* PlayerController = GetOwningPlayerController();
	if (!IsValid(PlayerController))
	{
		return;
	}
	
	GameBoardWidgetInstance = CreateWidget<UKDGGameBoardWidget>(PlayerController, GameBoardWidget);
	if (!IsValid(GameBoardWidgetInstance))
	{
		return;
	}
	
	GameBoardWidgetInstance->AddToViewport();
	
	if (GetWorld())
	{
		AKDGGameMode* GameMode = GetWorld()->GetAuthGameMode<AKDGGameMode>();
		if (IsValid(GameMode))
		{
			TurnManager = GameMode->GetTurnManager();
		}
	}
	
	if (!IsValid(TurnManager))
	{
		UE_LOG(LogTemp, Error, TEXT("HUD could not find the turn manager. Check the level's GameMode."));
		return;
	}

	TurnManager->OnColumnUpdated.AddUniqueDynamic(GameBoardWidgetInstance, &UKDGGameBoardWidget::HandleColumnUpdated);
	TurnManager->OnDiceNumbersChanged.AddUniqueDynamic(GameBoardWidgetInstance, &UKDGGameBoardWidget::SetDiceNumbers);
	TurnManager->OnScoresUpdated.AddUniqueDynamic(GameBoardWidgetInstance, &UKDGGameBoardWidget::HandleScoresUpdated);
	GameBoardWidgetInstance->OnPlayerColumnSelected.AddUniqueDynamic(TurnManager, &AKDGTurnManager::HandlePlayerColumnSelected);
	GameBoardWidgetInstance->OnGameRestarted.AddUniqueDynamic(TurnManager, &AKDGTurnManager::RestartGame);

	GameBoardWidgetInstance->SetDiceNumbers(TurnManager->GetPlayerDiceNumber(), TurnManager->GetAIDiceNumber());
	TurnManager->RefreshBoard();
}

void AKDGMainHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(TurnManager) && IsValid(GameBoardWidgetInstance))
	{
		TurnManager->OnColumnUpdated.RemoveDynamic(GameBoardWidgetInstance, &UKDGGameBoardWidget::HandleColumnUpdated);
		TurnManager->OnDiceNumbersChanged.RemoveDynamic(GameBoardWidgetInstance, &UKDGGameBoardWidget::SetDiceNumbers);
		TurnManager->OnScoresUpdated.RemoveDynamic(GameBoardWidgetInstance, &UKDGGameBoardWidget::HandleScoresUpdated);

		GameBoardWidgetInstance->OnPlayerColumnSelected.RemoveDynamic(TurnManager, &AKDGTurnManager::HandlePlayerColumnSelected);
		GameBoardWidgetInstance->OnGameRestarted.RemoveDynamic(TurnManager, &AKDGTurnManager::RestartGame);
	}

	Super::EndPlay(EndPlayReason);
}

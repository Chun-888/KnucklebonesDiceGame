// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGameBoardWidget.h"
#include "KDGDiceSlotWidget.h"

void UKDGGameBoardWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (IsValid(PlayerBoardGrid))
	{
		PlayerBoardGrid->OnColumnSelected.AddUniqueDynamic(this, &UKDGGameBoardWidget::HandlePlayerColumnSelected);
	}
}

void UKDGGameBoardWidget::SetDiceNumbers(int32 PlayerDiceNumber, int32 AIDiceNumber)
{
	if (IsValid(PlayerDiceSlot))
	{
		PlayerDiceSlot->SetDiceFaceTexture(PlayerDiceNumber);
	}

	if (IsValid(AIDiceSlot))
	{
		AIDiceSlot->SetDiceFaceTexture(AIDiceNumber);
	}

	if (IsValid(PlayerBoardGrid))
	{
		PlayerBoardGrid->SetPendingDiceValue(PlayerDiceNumber);
	}

	if (IsValid(AIBoardGrid))
	{
		AIBoardGrid->SetPendingDiceValue(AIDiceNumber);
	}
}

void UKDGGameBoardWidget::HandleColumnUpdated(bool bIsPlayer, int32 ColumnIndex, const TArray<int32>& DiceValues)
{
	UKDGBoardGridWidget* Grid = bIsPlayer ? PlayerBoardGrid.Get() : AIBoardGrid.Get();

	if (IsValid(Grid))
	{
		Grid->UpdateColumn(ColumnIndex, DiceValues);
	}
}

void UKDGGameBoardWidget::HandlePlayerColumnSelected(int32 ColumnIndex)
{
	OnPlayerColumnSelected.Broadcast(ColumnIndex);
}

// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGameBoardWidget.h"
#include "KDGDiceSlotWidget.h"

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
		PlayerBoardGrid->OnColumnSelected.AddDynamic(this, &UKDGGameBoardWidget::HandlePlayerColumnSelected);
	}

	if (IsValid(AIBoardGrid))
	{
		AIBoardGrid->SetPendingDiceValue(AIDiceNumber);
	}
}

void UKDGGameBoardWidget::HandlePlayerColumnSelected(int32 ColumnIndex)
{
	OnPlayerColumnSelected.Broadcast(ColumnIndex);
}

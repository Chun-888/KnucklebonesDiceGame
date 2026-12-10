// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGameBoardWidget.h"
#include "KDGBoardGridWidget.h"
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
	}

	if (IsValid(AIBoardGrid))
	{
		AIBoardGrid->SetPendingDiceValue(AIDiceNumber);
	}
}

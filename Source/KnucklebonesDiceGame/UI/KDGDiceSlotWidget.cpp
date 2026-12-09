// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGDiceSlotWidget.h"
#include "Components/Button.h"


void UKDGDiceSlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (DiceSlotButton)
	{
		DiceSlotButton->OnClicked.AddDynamic(this, &UKDGDiceSlotWidget::HandleSlotClicked);
		DiceSlotButton->OnHovered.AddDynamic(this, &UKDGDiceSlotWidget::HandleSlotHovered);
		DiceSlotButton->OnUnhovered.AddDynamic(this, &UKDGDiceSlotWidget::HandleSlotUnhovered);
	}
}

void UKDGDiceSlotWidget::HandleSlotClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("XXXXX_UKDGDiceSlotWidget::HandleSlot  Clicked"));
}

void UKDGDiceSlotWidget::HandleSlotHovered()
{
	UE_LOG(LogTemp, Warning, TEXT("XXXXX_UKDGDiceSlotWidget::HandleSlot  Hovered"));
}

void UKDGDiceSlotWidget::HandleSlotUnhovered()
{
	UE_LOG(LogTemp, Warning, TEXT("XXXXX_UKDGDiceSlotWidget::HandleSlot  UnHovered"));
}

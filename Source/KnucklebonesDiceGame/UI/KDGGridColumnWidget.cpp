// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGridColumnWidget.h"
#include "KDGDiceSlotWidget.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"

void UKDGGridColumnWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (!IsValid(DiceSlotWidgetClass) || !IsValid(DiceSlotColumn))
	{
		return;
	}

	int32 RowCounter = 0;
	while (RowCounter < TotalRowNumber) 
	{
		UKDGDiceSlotWidget* DiceSlotWidget = CreateWidget<UKDGDiceSlotWidget>(this, DiceSlotWidgetClass);

		if (!IsValid(DiceSlotWidget)) 
		{
			RowCounter++;
			continue;
		}

		DiceSlotColumn->AddChildToVerticalBox(DiceSlotWidget);
		DiceSlots.Add(DiceSlotWidget);
		
		RowCounter++;
	}

	if (IsValid(GridColumnButton))
	{
		GridColumnButton->OnClicked.AddDynamic(this, &UKDGGridColumnWidget::OnColumnButtonClicked);
	}
}

void UKDGGridColumnWidget::OnColumnButtonClicked()
{
	if (PendingDiceValue < 1 || PendingDiceValue > 6)
	{
		return;
	}

	for (UKDGDiceSlotWidget* DiceSlot : DiceSlots)
	{
		if (!IsValid(DiceSlot) || !DiceSlot->GetSlotAvailability())
		{
			continue;
		}
		
		DiceSlot->SetDiceFaceTexture(PendingDiceValue);
		OnColumnSelected.Broadcast(ColumnIndexNumber);

		break;
	}
}

void UKDGGridColumnWidget::SetPendingDiceValue(int32 DiceValue)
{
	PendingDiceValue = DiceValue;
}

void UKDGGridColumnWidget::SetColumnIndex(int32 IndexNumber)
{
	ColumnIndexNumber = IndexNumber;
}

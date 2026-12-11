// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGridColumnWidget.h"
#include "KDGDiceSlotWidget.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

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
	OnColumnSelected.Broadcast(ColumnIndexNumber);
}

void UKDGGridColumnWidget::RefreshDiceSlots(const TArray<int32>& DiceValues)
{
	for (int32 Index = 0; Index < DiceSlots.Num(); ++Index)
	{
		if (!IsValid(DiceSlots[Index]))
		{
			continue;
		}

		const int32 Value = DiceValues.IsValidIndex(Index) ? DiceValues[Index] : 0;

		DiceSlots[Index]->SetDiceFaceTexture(Value);
	}
}

void UKDGGridColumnWidget::SetColumnScore(int32 Score)
{
	if(IsValid(ColumnScoreText))
	{
		ColumnScoreText->SetText(FText::AsNumber(Score));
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

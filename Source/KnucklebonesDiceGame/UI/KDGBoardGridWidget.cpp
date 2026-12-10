// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGBoardGridWidget.h"
#include "KDGGridColumnWidget.h"
#include "Components/HorizontalBox.h"

void UKDGBoardGridWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (!IsValid(GridColumnWidgetClass) || !IsValid(GridColumnHorizontalBox))
	{
		return;
	}

	int32 ColumnCounter = 0;
	while (ColumnCounter < TotalColumnNumber)
	{
		UKDGGridColumnWidget* GridColumnWidget = CreateWidget<UKDGGridColumnWidget>(this, GridColumnWidgetClass);
		if (!IsValid(GridColumnWidget))
		{
			ColumnCounter++;
			continue;
		}
		
		GridColumnWidget->SetPendingDiceValue(PendingDiceValue);
		GridColumnHorizontalBox->AddChildToHorizontalBox(GridColumnWidget);
		DiceSlotColumns.Add(GridColumnWidget);
		ColumnCounter++;
	}
}

void UKDGBoardGridWidget::SetPendingDiceValue(int32 DiceValue)
{
	PendingDiceValue = DiceValue;
	
	for (UKDGGridColumnWidget* Column : DiceSlotColumns)
	{
		if (IsValid(Column))
		{
			Column->SetPendingDiceValue(DiceValue);
		}
	}
}

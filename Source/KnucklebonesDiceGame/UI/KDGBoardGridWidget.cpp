// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGBoardGridWidget.h"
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
		GridColumnWidget->SetColumnIndex(ColumnCounter);
		GridColumnWidget->OnColumnSelected.AddDynamic(this, &UKDGBoardGridWidget::HandleColumnSelected);

		GridColumnHorizontalBox->AddChildToHorizontalBox(GridColumnWidget);
		DiceSlotColumns.Add(GridColumnWidget);

		ColumnCounter++;
	}
}

void UKDGBoardGridWidget::HandleColumnSelected(int32 ColumnIndex)
{
	OnColumnSelected.Broadcast(ColumnIndex);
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

void UKDGBoardGridWidget::UpdateColumn(int32 ColumnIndex, const TArray<int32>& DiceValues)
{
	for (UKDGGridColumnWidget* Column : DiceSlotColumns)
	{
		if (IsValid(Column) && Column->GetColumnIndex() == ColumnIndex)
		{
			Column->RefreshDiceSlots(DiceValues);
			
			return;
		}
	}
}

void UKDGBoardGridWidget::UpdateColumnScores(const TArray<int32>& Scores)
{
	for (UKDGGridColumnWidget* Column : DiceSlotColumns)
	{
		if (!IsValid(Column))
		{
			continue;
		}

		const int32 ColumnIndex = Column->GetColumnIndex();

		const int32 Score = Scores.IsValidIndex(ColumnIndex) ? Scores[ColumnIndex] : 0;

		Column->SetColumnScore(Score);
	}
}

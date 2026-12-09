// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGGridColumnWidget.h"
#include "KDGDiceSlotWidget.h"
#include "Components/VerticalBox.h"
#include "Components/Button.h"

void UKDGGridColumnWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (!IsValid(DiceSlotWidget)) 
	{
		return;
	}

	int32 RowCounter = 0;
	while (RowCounter < TotalRowNumber) 
	{
		UKDGDiceSlotWidget* DiceSlot = CreateWidget<UKDGDiceSlotWidget>(this, DiceSlotWidget);

		if (!IsValid(DiceSlot)) 
		{
			continue;
		}

		DiceSlotColumn->AddChildToVerticalBox(DiceSlot);
		DiceSlots.Add(DiceSlot);
		
		RowCounter++;
	}

	if (IsValid(GridColumnButton))
	{
		GridColumnButton->OnClicked.AddDynamic(this, &UKDGGridColumnWidget::OnColumnButtonClicked);
	}
}

void UKDGGridColumnWidget::OnColumnButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("XXXX OnColumnButtonClicked()"));
}

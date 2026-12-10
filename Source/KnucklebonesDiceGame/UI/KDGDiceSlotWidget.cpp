// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGDiceSlotWidget.h"
#include "Components/Image.h"
#include "KnucklebonesDiceGame/Data/KDGDiceVisualDataAsset.h"

void UKDGDiceSlotWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	SetDiceFaceTexture(DiceNumber);
}

void UKDGDiceSlotWidget::SetDiceFaceTexture(int32 DiceFaceNumber)
{
	if (DiceFaceNumber == 0)
	{
		SetSlotAvailability(true);
		return;
	}

	if (DiceFaceNumber < 1 || DiceFaceNumber > 6)
	{
		return;
	}

	if (!IsValid(DiceVisualData) || !IsValid(DiceSlotImage))
	{
		UE_LOG(LogTemp, Warning, TEXT("Dice slot requires DiceVisualData and DiceSlotImage."));
		return;
	}

	UTexture2D* Texture = DiceVisualData->GetTextureForValue(DiceFaceNumber);

	if (!IsValid(Texture))
	{
		UE_LOG(LogTemp, Warning, TEXT("Missing dice texture for value %d."), DiceFaceNumber);
		return;
	}

	DiceNumber = DiceFaceNumber;
	DiceSlotImage->SetBrushFromTexture(Texture);
	SetSlotAvailability(false);
}

void UKDGDiceSlotWidget::SetSlotAvailability(bool bIsAvailable)
{
	bIsSlotAvailable = bIsAvailable;
	if (bIsAvailable)
	{
		DiceNumber = 0;
	}

	if (IsValid(DiceSlotImage))
	{
		if (bIsAvailable)
		{
			DiceSlotImage->SetBrushFromTexture(nullptr);
		}
		DiceSlotImage->SetColorAndOpacity(bIsAvailable ? FLinearColor::Black : FLinearColor::White);
	}
}

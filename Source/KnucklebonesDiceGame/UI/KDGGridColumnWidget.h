// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KDGGridColumnWidget.generated.h"

class UVerticalBox;
class UButton;
class UKDGDiceSlotWidget;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API UKDGGridColumnWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct();

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> DiceSlotColumn;

	// Click to place the dice into that column
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> GridColumnButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KDG|Dice")
	TSubclassOf<UKDGDiceSlotWidget> DiceSlotWidget;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KDG|Dice")
	int32 TotalRowNumber = 3;

private:
	TArray<TObjectPtr<UKDGDiceSlotWidget>> DiceSlots;

	UFUNCTION()
	void OnColumnButtonClicked();
};

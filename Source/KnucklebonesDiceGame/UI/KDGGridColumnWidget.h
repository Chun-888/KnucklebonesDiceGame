// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KDGGridColumnWidget.generated.h"

class UTextBlock;
class UVerticalBox;
class UButton;
class UKDGDiceSlotWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FKDGOnColumnSelected, int32, ColumnIndex);

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API UKDGGridColumnWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable)
	FKDGOnColumnSelected OnColumnSelected;

	void RefreshDiceSlots(const TArray<int32>& DiceValues);
	
	void SetColumnScore(int32 Score);
	void SetPendingDiceValue(int32 DiceValue);
	void SetColumnIndex(int32 IndexNumber);
	int32 GetColumnIndex() const { return ColumnIndexNumber; }
	
protected:
	virtual void NativeOnInitialized() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> DiceSlotColumn;

	// Click to place the dice into that column
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> GridColumnButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ColumnScoreText;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KDG|Dice")
	TSubclassOf<UKDGDiceSlotWidget> DiceSlotWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KDG|Dice")
	int32 TotalRowNumber = 3;

private:
	UPROPERTY()
	TArray<TObjectPtr<UKDGDiceSlotWidget>> DiceSlots;

	UFUNCTION()
	void OnColumnButtonClicked();
	
	int32 PendingDiceValue = 0;
	int32 ColumnIndexNumber = 0;
};

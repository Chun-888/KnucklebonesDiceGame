// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KDGBoardGridWidget.generated.h"

class UHorizontalBox;
class UKDGGridColumnWidget;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API UKDGBoardGridWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetPendingDiceValue(int32 DiceValue);
	
protected:
	virtual void NativeOnInitialized() override;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> GridColumnHorizontalBox;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KDG|Dice")
	TSubclassOf<UKDGGridColumnWidget> GridColumnWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KDG|Dice")
	int32 TotalColumnNumber = 3;
	
private:
	UPROPERTY()
	TArray<TObjectPtr<UKDGGridColumnWidget>> DiceSlotColumns;
	
	int32 PendingDiceValue = 0;
};

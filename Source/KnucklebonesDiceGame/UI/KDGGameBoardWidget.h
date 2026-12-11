// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KDGBoardGridWidget.h"
#include "KDGGameBoardWidget.generated.h"

class UKDGDiceSlotWidget;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API UKDGGameBoardWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable)
	FKDGOnColumnSelected OnPlayerColumnSelected;

	UFUNCTION()
	void SetDiceNumbers(int32 PlayerDiceNumber, int32 AIDiceNumber);
	
	UFUNCTION()
	void HandleColumnUpdated(bool bIsPlayer, int32 ColumnIndex, const TArray<int32>& DiceValues);

	FORCEINLINE UKDGDiceSlotWidget* GetPlayerDiceSlot() const { return PlayerDiceSlot; }
	FORCEINLINE UKDGDiceSlotWidget* GetAIDiceSlot() const { return AIDiceSlot; }
	
	FORCEINLINE UKDGBoardGridWidget* GetPlayerBoardGrid() const { return PlayerBoardGrid; }
	FORCEINLINE UKDGBoardGridWidget* GetAIBoardGrid() const { return AIBoardGrid; }
	
protected:
	
	virtual void NativeOnInitialized() override;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UKDGDiceSlotWidget> PlayerDiceSlot;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UKDGDiceSlotWidget> AIDiceSlot;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UKDGBoardGridWidget> PlayerBoardGrid;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UKDGBoardGridWidget> AIBoardGrid;

private:
	UFUNCTION()
	void HandlePlayerColumnSelected(int32 ColumnIndex);
};

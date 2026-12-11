// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KDGBoardGridWidget.h"
#include "KDGGameBoardWidget.generated.h"

class UBackgroundBlur;
class UTextBlock;
class UKDGDiceSlotWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FKDGOnGameRestarted);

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

	UPROPERTY(BlueprintAssignable)
	FKDGOnGameRestarted OnGameRestarted;

	UFUNCTION()
	void SetDiceNumbers(int32 PlayerDiceNumber, int32 AIDiceNumber);
	
	UFUNCTION()
	void HandleColumnUpdated(bool bIsPlayer, int32 ColumnIndex, const TArray<int32>& DiceValues);

	UFUNCTION()
	void HandleScoresUpdated(const TArray<int32>& PlayerColumnScores, const TArray<int32>& AIColumnScores, int32 PlayerTotalScore, int32 AITotalScore, bool bGameFinished);

	UFUNCTION()
	void HandleRestartGame();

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

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PlayerTotalScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> AITotalScoreText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBackgroundBlur> BackgroundBlur;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MatchResultText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RestartGameButton;

private:
	UFUNCTION()
	void HandlePlayerColumnSelected(int32 ColumnIndex);
};

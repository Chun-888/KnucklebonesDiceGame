// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KDGTurnManager.generated.h"

class AKDGAIController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FKDGOnDiceNumbersChanged, int32, PlayerDiceNumber, int32, AIDiceNumber);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FKDGOnColumnUpdated, bool, bIsPlayer, int32, ColumnIndex, const TArray<int32>&, DiceValues);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FKDGOnScoresUpdated, const TArray<int32>&, PlayerColumnScores, const TArray<int32>&, AIColumnScores, 
	int32, PlayerTotalScore, int32, AITotalScore, bool, bGameFinished);

USTRUCT()
struct FKDGColumnData
{
	GENERATED_BODY()

	UPROPERTY()
	bool bIsPlayer = false;
	
	UPROPERTY()
	int32 ColumnIndex = INDEX_NONE;
	
	UPROPERTY()
	int32 DiceValue = 0;
};

UCLASS()
class KNUCKLEBONESDICEGAME_API AKDGTurnManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AKDGTurnManager();
	
	void SetAIController(AKDGAIController* InAIController);

	UFUNCTION(BlueprintCallable, Category = "KDG|Dice")
	void RollPlayerDice();

	UFUNCTION(BlueprintCallable, Category = "KDG|Dice")
	void RollAIDice();

	UFUNCTION()
	void HandlePlayerColumnSelected(int32 ColumnIndex);
	
	UFUNCTION(BlueprintCallable, Category = "KDG|Match")
	void RestartGame();

	FORCEINLINE int32 GetPlayerDiceNumber() const { return PlayerDiceNumber; }
	FORCEINLINE int32 GetAIDiceNumber() const { return AIDiceNumber; }
	FORCEINLINE TArray<FKDGColumnData> GetColumnDatas() const { return ColumnDatas; }

	UPROPERTY(BlueprintAssignable, Category = "KDG|Dice")
	FKDGOnDiceNumbersChanged OnDiceNumbersChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "KDG|Board")
	FKDGOnColumnUpdated OnColumnUpdated;

	UPROPERTY(BlueprintAssignable, Category = "KDG|Score")
	FKDGOnScoresUpdated OnScoresUpdated;

	// Used by the HUD to display the initial/current board.
	void RefreshBoard();

private:
	UPROPERTY()
	TObjectPtr<AKDGAIController> AIController;
	
	TArray<FKDGColumnData> ColumnDatas;
	
	int32 PlayerDiceNumber = 0;
	int32 AIDiceNumber = 0;
	int32 ClickedColumnIndex = 0;
	
	bool bIsPlayerTurn = true;
	bool bMatchFinished = false;
	
	bool CheckMatchFinished();
	bool CheckSelectedColumn(int32 ColumnIndex);
	void ResolveSelectedColumn(int32 ColumnIndex);
	bool TryAddDiceData(int32 ColumnIndex);
	void SwitchTurn();
	
	void NotifyColumnUpdated(bool bForPlayer, int32 ColumnIndex);

	int32 CalculateColumnScore(bool bForPlayer, int32 ColumnIndex) const;
	
	// Check Row (opponent and self)
	// -> destroy
	// -> calculate
	// Resolve Score
	// refresh UI
};

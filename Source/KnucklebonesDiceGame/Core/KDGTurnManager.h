// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KDGTurnManager.generated.h"

class AKDGAIController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FKDGOnDiceNumbersChanged, int32, PlayerDiceNumber, int32, AIDiceNumber);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FKDGOnColumnUpdated, bool, bIsPlayer, int32, ColumnIndex, const TArray<int32>&, DiceValues);

USTRUCT()
struct FKDGColumnData
{
	GENERATED_BODY()

	UPROPERTY()
	bool bIsPlayer;
	
	UPROPERTY()
	int32 ColumnIndex;
	
	UPROPERTY()
	int32 DiceValue;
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

private:
	UPROPERTY()
	TObjectPtr<AKDGAIController> AIController;
	
	FKDGColumnData ColumnData;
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
	
	// Check Row (opponent and self)
	// -> destroy
	// -> calculate
	// Resolve Score
	// refresh UI
};

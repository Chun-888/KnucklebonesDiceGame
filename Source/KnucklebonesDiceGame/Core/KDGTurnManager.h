// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KDGTurnManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FKDGOnDiceNumbersChanged, int32, PlayerDiceNumber, int32, AIDiceNumber);

UCLASS()
class KNUCKLEBONESDICEGAME_API AKDGTurnManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AKDGTurnManager();

	UFUNCTION(BlueprintCallable, Category = "KDG|Dice")
	void RollPlayerDice();

	UFUNCTION(BlueprintCallable, Category = "KDG|Dice")
	void RollAIDice();

	UFUNCTION()
	void HandlePlayerColumnSelected(int32 ColumnIndex);

	FORCEINLINE int32 GetPlayerDiceNumber() const { return PlayerDiceNumber; }
	FORCEINLINE int32 GetAIDiceNumber() const { return AIDiceNumber; }

	UPROPERTY(BlueprintAssignable, Category = "KDG|Dice")
	FKDGOnDiceNumbersChanged OnDiceNumbersChanged;

private:
	int32 PlayerDiceNumber = 0;
	int32 AIDiceNumber = 0;
};

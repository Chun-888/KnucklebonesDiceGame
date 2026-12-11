// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "KDGAIController.generated.h"

class AKDGTurnManager;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API AKDGAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	int32 ChooseColumn(int32 AIDiceNumber);
	
	void SetTurnManager(AKDGTurnManager* TurnManagerRef);
	
private:
	UPROPERTY()
	TObjectPtr<AKDGTurnManager> TurnManager;
	
	int32 GetMostSameNumberColumnIndex(int32 AIDiceNumber, bool IsPlayerTurn);
	int32 GetAvailableColumnIndex();
};

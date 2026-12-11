// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "KDGGameMode.generated.h"

class AKDGTurnManager;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API AKDGGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	FORCEINLINE AKDGTurnManager* GetTurnManager() { return TurnManager; }
	
protected:
	virtual void InitGameState() override;
	virtual void BeginPlay() override;
	
private:
	UPROPERTY()
	TObjectPtr<AKDGTurnManager> TurnManager;

};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "KDGMainHUD.generated.h"

class UKDGGameBoardWidget;
class AKDGTurnManager;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API AKDGMainHUD : public AHUD
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	UPROPERTY(EditDefaultsOnly, Category="KDG|UI")
	TSubclassOf<UKDGGameBoardWidget> GameBoardWidget;
	
private:
	UPROPERTY()
	TObjectPtr<UKDGGameBoardWidget> GameBoardWidgetInstance;
	
	UPROPERTY()
	TObjectPtr<AKDGTurnManager> TurnManager;
	
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "KDGPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API AKDGPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
private:
	
	// Press: number = -> HUD -> Widget -> Widget
	// bIsClicked = true;
	
	// *move mouse to other box*
	// bIsClicked = true;
	// bHover = true
	
	// *Release Mouse*
	// if bIsClicked = true and bHover
	// bIsClicked = false
	
	// *end hover without release*
	// bHover = false;
};

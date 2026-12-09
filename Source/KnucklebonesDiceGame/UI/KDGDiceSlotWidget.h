// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KDGDiceSlotWidget.generated.h"

class UButton;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API UKDGDiceSlotWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct();
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DiceSlotButton;
	
	UFUNCTION()
	void HandleSlotClicked();

	UFUNCTION()
	void HandleSlotHovered();

	UFUNCTION()
	void HandleSlotUnhovered();
};

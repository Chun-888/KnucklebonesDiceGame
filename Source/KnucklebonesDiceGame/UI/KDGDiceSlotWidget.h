// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KDGDiceSlotWidget.generated.h"

class UImage;
class UKDGDiceVisualDataAsset;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API UKDGDiceSlotWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetDiceFaceTexture(int32 DiceNumber);
	void SetSlotAvailability(bool bIsAvailable);
	
	FORCEINLINE bool GetSlotAvailability() const { return bIsSlotAvailable; }
	FORCEINLINE int32 GetDiceNumber() const { return DiceNumber; }
	
protected:
	virtual void NativeOnInitialized() override;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> DiceSlotImage;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "KDG|Dice")
	TObjectPtr<UKDGDiceVisualDataAsset> DiceVisualData;

private:
	bool bIsSlotAvailable = true;
	int32 DiceNumber = 0;
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "KDGDiceVisualDataAsset.generated.h"

class UTexture2D;

/**
 * 
 */
UCLASS()
class KNUCKLEBONESDICEGAME_API UKDGDiceVisualDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dice")
	TMap<int32, TObjectPtr<UTexture2D>> DiceFaceTextures;

	UTexture2D* GetTextureForValue(int32 DiceValue) const;
};

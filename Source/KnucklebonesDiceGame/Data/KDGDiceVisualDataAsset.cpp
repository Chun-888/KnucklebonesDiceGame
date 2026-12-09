// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGDiceVisualDataAsset.h"

UTexture2D* UKDGDiceVisualDataAsset::GetTextureForValue(int32 DiceValue) const
{
	if (const TObjectPtr<UTexture2D>* FoundTexture = DiceFaceTextures.Find(DiceValue))
	{
		return *FoundTexture;
	}

	return nullptr;
}
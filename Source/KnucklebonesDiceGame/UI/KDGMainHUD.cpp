// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGMainHUD.h"
#include "KDGGameBoardWidget.h"

void AKDGMainHUD::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsValid(GameBoardWidget))
	{
		return;
	}
	
	APlayerController* PlayerController = GetOwningPlayerController();
	if (!IsValid(PlayerController))
	{
		return;
	}
	
	GameBoardWidgetInstance = CreateWidget<UKDGGameBoardWidget>(PlayerController, GameBoardWidget);
	if (!IsValid(GameBoardWidgetInstance))
	{
		return;
	}
	
	GameBoardWidgetInstance->AddToViewport();
}

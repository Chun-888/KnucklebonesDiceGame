// Fill out your copyright notice in the Description page of Project Settings.


#include "KDGPlayerController.h"

void AKDGPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
	
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockOnCapture);
	SetInputMode(InputMode);
}

void AKDGPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
}

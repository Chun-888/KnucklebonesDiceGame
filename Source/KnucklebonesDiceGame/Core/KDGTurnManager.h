// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KDGTurnManager.generated.h"

UCLASS()
class KNUCKLEBONESDICEGAME_API AKDGTurnManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AKDGTurnManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


	//Generate Number when reach player or AI turn
	//Boardcast to Dice slot?
	//Player click column, get the random generated number

};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Controller.h"
#include "DetachablePlayerController.generated.h"

/**
 * @author Noah Gartenberg
 * @date created: 11/19/2026
 * @date last modified: 11/19/2026
 *
 * This class provides the basic functionality for the player's control over the character and interaction
 * This class should not handle input, just what it's possessing and unpossessing
 * So tracking player state and stuff
 */
UCLASS(Blueprintable,BlueprintType)
class AIFINAL_API ADetachablePlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	// Sets default values for this actor's properties
	ADetachablePlayerController();

	
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//need to add the input mapping context of the pawn
	virtual void OnPossess(APawn* InPawn) override;

	//need to remove the input mapping context of the pawn
	virtual void OnUnPossess() override;
};

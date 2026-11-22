// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputMappingContext.h"
#include "Interfaces/PawnHasIMC.h"
#include "DetachableController.generated.h"

/**
 * The goal for this class is to provide a class
 * that can detach from its current pawn and then reattach
 * to the human controller class
 *
 * I couldn't figure out how to do my input mapping context component
 * in a way that would provably work, so we're back to hardcoding things
 *
 * Beyond that, this is really just a standard player controller,
 * specifically based on the simple AI Controller
 *
 * It should manage input mappings,
 * respawn the player when the pawn is destroyed
 */
UCLASS(Abstract,Config="Game")
class AIFINAL_API ADetachableController : public APlayerController, public IPawnHasIMC
{
	GENERATED_BODY()
protected:
	/** Universal input mapping contexts for this player */
	/** pausing, etc... */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	/** Character class to respawn when the possessed pawn is destroyed */
	UPROPERTY(EditAnywhere, Category="Shooter|Respawn")
	TSubclassOf<ACharacter> CharacterClass;

	/** Tag to grant the possessed pawn to flag it as the player */
	UPROPERTY(EditAnywhere, Category="Shooter|Player")
	FName PlayerPawnTag = FName("Player");

protected:

	/** Gameplay Initialization */
	virtual void BeginPlay() override;

	/** Initialize input bindings */
	virtual void SetupInputComponent() override;
protected:
	// === implementation of interface for IMCs
	virtual void AddMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context, int Priority) override;
	virtual void RemoveMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context) override;

	
protected:
	/** Handling possession */
	//tells its possessed pawn to add its mappings
	virtual void OnPossess(APawn* InPawn) override;

	//tells possessed pawn to remove its mappings
	virtual void OnUnPossess() override;

	/** Called if the possessed pawn is destroyed */
	UFUNCTION()
	void OnPawnDestroyed(AActor* DestroyedActor);

	/** Called when the possessed pawn is damaged */
	UFUNCTION()
	void OnPawnDamaged(float LifePercent);
};

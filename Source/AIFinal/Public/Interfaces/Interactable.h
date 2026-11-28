// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

class ADetachableController;
// This class does not need to be modified.
UINTERFACE(BlueprintType)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * @author Noah Gartenberg
 * @date created: 11/19/2026
 * @date last modified: 11/19/2026
 *
 * This class provides a common foundation of method calls for the objects a player can interact with
 * Not all objects can be interacted with at once, and not all have the same allow conditions
 *
 * This should be implemented by the Actor classes, and the component that houses the interactions, not the components that can actually be interacted with
 */
class AIFINAL_API IInteractable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
	
	
public:
	// Executes any functionality when the player begins interacting with the object
	UFUNCTION()
	virtual void StartInteract(AController* Controller, APawn* ControlledPawn) {return;}
	// Optional function call --- executes a call each tick mid-interaction
	UFUNCTION()
	virtual void InteractTick(AController* Controller, float deltaTime) {return;}

	// Executes any functionality when the player begins interacting with the object
	UFUNCTION()
	virtual void EndInteract(AController* Controller) {return;}

	// Returns true if the player can interact with the object or false otherwise
	UFUNCTION()
	virtual bool CanInteract(AController* Controller, APawn* ControlledPawn) {return false;}

	// Returns true if the object should tick each frame during an interaction 
	UFUNCTION()
	virtual bool ShouldTickInteract() {return false;}

	// when true, the interaction requires possessing the object and has its own controls --- this is a hacky way for me to ensure that for things like levers where the act of physically pulling them
	// is something the player must do, the game knows to possess the object, and thereby it can immobilize the player which is what I really want --- for objects to be picked up and carried, they can be picked up and carried
	UFUNCTION()
	virtual bool ShouldPossessToInteract() {return false;}
};

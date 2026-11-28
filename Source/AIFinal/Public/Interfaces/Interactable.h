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

//pass in to call and ensure that the focused component can get unoutlined and etc... 
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteractComplete);

class AIFINAL_API IInteractable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
protected:
	// Returns true if the player can interact with the object or false otherwise, and calls the OnInteractComplete when the function finishes
	UFUNCTION()
	virtual bool CanInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent) {return false;}
	
	/**
	 * Highlights the component (renders custom depth), and draws the text above it --- passing in all params in case it has necessary requisite info
	 * like if the text should change depending on something related to the player
	 * @param Controller 
	 * @param ControlledPawn 
	 * @param RequestedInteractableComponent 
	 */
	UFUNCTION()
	virtual void PutComponentInFocus(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent) {return;};
public:
	// Executes any functionality when the player begins interacting with the object
	UFUNCTION()
	virtual void StartInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent, FOnInteractComplete OnInteractComplete) {return;}
	// Optional function call --- executes a call each tick mid-interaction
	UFUNCTION()
	virtual void InteractTick(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent, float deltaTime) {return;}

	// Executes any functionality when the player begins interacting with the object
	UFUNCTION()
	virtual void EndInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent) {return;}


	// Returns true if the object should tick each frame during an interaction 
	UFUNCTION()
	virtual bool ShouldTickInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent) {return false;}

	// when true, the interaction requires possessing the object and has its own controls --- this is a hacky way for me to ensure that for things like levers where the act of physically pulling them
	// is something the player must do, the game knows to possess the object, and thereby it can immobilize the player which is what I really want --- for objects to be picked up and carried, they can be picked up and carried
	UFUNCTION()
	virtual bool ShouldPossessToInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent) {return false;}

	/**
	 * This function should check if a requested component is interactable, and if it is, outline (render custom depth), and display the highlight text
	 * @param Controller the controller of the player
	 * @param ControlledPawn the pawn the player currently controls
	 * @param RequestedInteractableComponent the component they want to interact with
	 * @return true if it is interactable, and false otherwise
	 */
	UFUNCTION()
	virtual bool TryFocusInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent);

	/**
	 * This function will remove custom depth from the outlined component and stop rendering any text and stuff
	 * @param Controller 
	 * @param ControlledPawn 
	 * @param RequestedInteractableComponent 
	 */
	UFUNCTION()
	virtual void StopFocusInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent) {return;};
	
};




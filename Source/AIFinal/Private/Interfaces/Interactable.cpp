// Fill out your copyright notice in the Description page of Project Settings.

#include "Interactable.h"
bool IInteractable::TryFocusInteract(AController* Controller, APawn* ControlledPawn, UPrimitiveComponent* RequestedInteractableComponent)
{
	bool CanInteract = IInteractable::CanInteract(Controller, ControlledPawn, RequestedInteractableComponent);
	if (!CanInteract)
	{
		return false;
	}

	PutComponentInFocus(Controller, ControlledPawn, RequestedInteractableComponent);
	return true;
}
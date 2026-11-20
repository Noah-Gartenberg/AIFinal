// Fill out your copyright notice in the Description page of Project Settings.


#include "AIFinal/Public/Interfaces/Interactable.h"


// Add default functionality here for any IInteractable functions that are not pure virtual.
void IInteractable::StartInteract(ADetachablePlayerController* Control)
{
}

void IInteractable::InteractTick(ADetachablePlayerController* Control, float deltaTime)
{
}

void IInteractable::EndInteract(ADetachablePlayerController* Control)
{
}

bool IInteractable::CanInteract()
{
	return false;
}

bool IInteractable::ShouldTickInteract()
{
	return false;
}

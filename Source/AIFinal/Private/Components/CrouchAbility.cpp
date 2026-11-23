// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/CrouchAbility.h"

#include "AIFinal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"


// Sets default values for this component's properties
UCrouchAbility::UCrouchAbility()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

bool UCrouchAbility::ToggleCrouch(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule)
{
	//setting boolean value here to ensure I know what this value will become which is what is being returned
	bool newCrouchingValue = !IsCrouched;
	if (!IsCrouched && CanCrouch())
	{
		StartCrouch(CharacterMovement,Capsule);
	}
	else
	{
		EndCrouch(CharacterMovement,Capsule);
	}
	
	
	return newCrouchingValue;
}

void UCrouchAbility::SetCanCrouch(bool NewCanCrouch)
{
	//early return
	if (CanCrouch == NewCanCrouch)
	{
		return;
	}

	//conditions for early return: Isn't crouching or now CanCrouch --- if not crouching, doesn't matter
	//and if is crouching when shouldn't be (like took hand off button) and it became can crouch, that doesn't matter
	if (!IsCrouched || CanCrouch) 
	{
		return;
	}

	//get capsule and character movement components from parent
	UCapsuleComponent* Capsule = GetOwner()->GetComponentByClass<UCapsuleComponent>();
	UCharacterMovementComponent* CharacterMovement = GetOwner()->GetComponentByClass<UCharacterMovementComponent>();

	if (Capsule == nullptr || CharacterMovement == nullptr)
	{
		UE_LOG(LogAIFinal,Error,TEXT("Owner lacked either a capusle or a character movement"))
		return;
	}
	
	//if is crouching and now shouldn't be, stop crouching
	EndCrouch(CharacterMovement,Capsule);
}

void UCrouchAbility::StartCrouch(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule)
{
	CharacterMovement->MaxFlySpeed = CrouchMoveSpeed;
}

void UCrouchAbility::CrouchStep(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule)
{
}

void UCrouchAbility::EndCrouch(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule)
{
	CharacterMovement->MaxFlySpeed = StandingMoveSpeed;
}

void UCrouchAbility::ExpireCrouchHandle()
{
	if (SpaceCheckHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(SpaceCheckHandle);
		SpaceCheckHandle.Invalidate();
	}
}

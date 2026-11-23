// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CrouchAbility.generated.h"

class UCharacterMovementComponent;
class UCapsuleComponent;
/**
 * TODO: On hold until I can add in handles to the curve animation subsystem and clean up generally speaking the code in this file
 * 
 * Plus also this feature isn't even necessary for this
 * This class enables the player to crouch --- making themselves smaller
 * Note to self, an interesting way to handle this would be to make it so that so long as the player can keep a consistent ish side facing the enemy, the enemy assumes that they are hot due to the sun/other things
 *  --- but it needs to be the sun facing side
 *
 * Code is definitely not good code, and also this is using:
 * https://trueoutlaw.medium.com/how-to-make-your-character-crouch-in-unreal-engine-5-0abdb88575f4
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AIFINAL_API UCrouchAbility : public UActorComponent
{
	GENERATED_BODY()
private:
	//indicates if the user is currently crouched (true) or not (false)
	// this should not change until the character is fully standing
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	bool IsCrouched = false;
protected:
	//variables for whether (true) or not (false) the crouch is allowed
	//allowed means enabled, it is not a conversation of if it physically has the space
	UPROPERTY(EditAnywhere,Category="Crouch|Conditions")
	bool CanCrouch = true;
	
	//Variables for actually setting up the crouch
	UPROPERTY(EditAnywhere,Category="Crouch|Constants")
	const float CrouchedCapsuleHalfHeight = 40;
	UPROPERTY(EditAnywhere,Category="Crouch|Constants")
	const float StandingCapsuleHalfHeight = 96;
	UPROPERTY(EditAnywhere,Category="Crouch|Constants")
	const float CrouchTime = 0.75f;
	UPROPERTY(EditAnywhere,Category="Crouch|Constants")
	const float StandTime = 0.75f;
	UPROPERTY(EditAnywhere,Category="Crouch|Constants")
	const float CrouchMoveSpeed = 400;
	UPROPERTY(EditAnywhere,Category="Crouch|Constants")
	const float StandingMoveSpeed = 600;

private:
	//variables for the stand up check --- using a spherecast
		//check must go upwards, so it may need an offset of height but otherwise,
		//assuming it goes all the way up, it should be good
	bool hasFoundStandUpSpot = false;

	FTimerHandle SpaceCheckHandle;

	//the sphere cast starts at the capsule's shrunk location + this offset amount
	UPROPERTY(EditAnywhere,Category="Crouch|Constants|Stand Up Check")
	const float StartOffsetFromPos = 30;

	//add this to the sphere cast's local z coordinate to get the local z coordinate of the end of the sphere cast - radius
	UPROPERTY(EditAnywhere,Category="Crouch|Constants|Stand Up Check")
	const float SphereCastEndDistance = 60;

	//radius of the sphere cast
	UPROPERTY(EditAnywhere,Category="Crouch|Constants|Stand Up Check")
	const float SphereCastRadius= 60;
	
	
public:
	// Sets default values for this component's properties
	UCrouchAbility();;

	/*
	 *This function toggles crouch and then returns if it is now crouched or not
	 *--- it returns when the method is called, not when the player is fully crouching yet
	 */
	UFUNCTION(BlueprintCallable)
	bool ToggleCrouch(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule);

	//this should set the new value for can crouch, and stop the player from crouching if they are currently doing so
	UFUNCTION(BlueprintCallable)
	void SetCanCrouch(bool NewCanCrouch);

	//true if can crouch, and false otherwise
	UFUNCTION(BlueprintCallable)
	bool GetCanCrouch() {return CanCrouch;}

	//true if is crouching, false otherwise
	UFUNCTION(BlueprintCallable)
	bool GetIsCrouched() {return IsCrouched;}
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	void StartCrouch(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule);

	//Step of process required to actually crouch --- animation
	void CrouchStep(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule);

	void EndCrouch(UCharacterMovementComponent* CharacterMovement, UCapsuleComponent* Capsule);

private:
	//checks if timer is valid, and if it is, clears it and marks it as invalid
	void ExpireCrouchHandle();
};

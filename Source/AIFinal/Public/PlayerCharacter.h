// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIFinal.h"
#include "HealthDelegates.h"
#include "GameFramework/Character.h"
#include "Interfaces/PawnHasIMC.h"
#include "PlayerCharacter.generated.h"

/**
 * This class exists to provide the basic player functionality
 * Removing jump ability ensures that I do not need to worry about
 * any jumping puzzle usage, but does mean I need to worry about players going where they shouldn't
 *		maybe I embrace this. The player can go anywhere, but often, other things can get to the player
 *		too. And that doesn't necessarily mean that it is safe
 *		So yeah, I'll cut jumping and just have jetpack always on outside of the ship
* Health (necessary --- static integer)
 * Movement (necessary)
 *	Sprint (cut --- no jumping, no need for gravity, no need for sprinting)
 *	Crouch (use to make self smaller --- on hold)
 * Looking around (necessary)
 * Flight (necessary --- cut jumping --- priority)
 * - Anchor/Grapple hook (non-necessary)
 * The capability for interaction (necessary --- possessing)
 * - Using
 * - Picking up
 * - Moving
 * - Placing
 * capability for using objects (inventory --- how?)
 * - Blow torch
 * - Repair kit
 * - O2 tank (automatic)
 * - flare gun
 * - Healing item
 * 
 */

class UAcJetpack;
struct FInputActionValue;
class UCameraComponent;
class UInputAction;
//DECLARE_LOG_CATEGORY_EXTERN(FLogCategoryLogAIFinal, Log, All);

UCLASS(Abstract,BlueprintType,Blueprintable)
class AIFINAL_API APlayerCharacter : public ACharacter, public IPawnHasImc, public IHealthDelegates
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;
	
	/** Name of the first person mesh weapon socket */
	UPROPERTY(EditAnywhere, Category ="Weapons")
	FName FirstPersonWeaponSocket = FName("HandGrip_L");

private:
	bool JetpackActive = false;
protected:
	// --- movement impacting variables

	
	//a variable that affects the scale factor of movement
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input|Movement", meta=(ClampMin=0))
	float MoveMultiplier = 50;

	//adjusts how fast the player can turn the camera up and down
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Input|Look", meta=(ClampMin=0))
	float PitchChangeMultiplier = 50;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Input|Look", meta=(ClampMin=0))
	float YawChangeMultiplier = 70;

protected:
	// Input actions
	UPROPERTY(EditAnywhere,Category="Input",meta=(ClampMin=0))
	int InputContextPriority = 0;
	
	UPROPERTY(EditAnywhere,Category="Input")
	TObjectPtr<UInputMappingContext> InputMappingContext;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere,Category = "Input")
	TObjectPtr<UInputAction> JetpackAction;

	UPROPERTY(EditAnywhere,Category="Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere,Category = "Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditAnywhere,Category="Input")
	TObjectPtr<UInputAction> SprintAction;
protected:
	// --- input functions ---
		// --- Called from input actions
		// --- do not actually do the changes to call inputs

	void MoveInput(const FInputActionValue& Value);
	void LookInput(const FInputActionValue& Value);
	void JetpackInput(const FInputActionValue& Value);
	//void CrouchToggle();
	//void InteractInput(const FInputActionValue& Value);
	//void AnchorInput(const FInputActionValue& Value);
	//void GrappleInput(const FInputActionValue& Value);
	//void InventoryInput(const FInputActionValue& Value);
	//void UseHotBarItemInput(const FInputActionValue& Value);

		// --- called by the input action bound methods ---
		// --- actually do changes
	void Move(float Right, float Forward);
	void Look(float Yaw, float Pitch);

	//void CrouchStart();
	//void CrouchEnd();
	void Jetpack(float Direction);
public:
	// Sets default values for this character's properties
	APlayerCharacter();

protected:
	// === implementation of interface for IMCs
	virtual void AddMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context, int Priority) override;
	virtual void RemoveMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context) override;
	
public:
	//for implementing interface
	virtual void RemoveMappings(ULocalPlayer* TheLocalPlayer) override;
	virtual void AddMappings(ULocalPlayer* TheLocalPlayer) override;

	// --- Implementing IHealthDelegates ---
protected:
	UPROPERTY(BlueprintAssignable)
	FOnHealthChanged OnHealthChanged;
	UPROPERTY(BlueprintAssignable)
	FOnKilled OnKilled;
public:
	virtual FOnHealthChanged& GetOnHealthChanged() override { return OnHealthChanged; }
	virtual FOnKilled& GetOnKilled() override {return OnKilled;}
	
public:
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
public:
	//sets jetpack active to true, sets movement mode to flying, sets gravity to none, sets the orient to rotation to include camera pitch and not just yaw
	UFUNCTION(BlueprintCallable)
	void ActivateJetpack();

	//sets jetpack active to false, sets movement mode to walking, sets gravity to none, and orients player to right side right, and sets orient to control rotation to not include camera
	UFUNCTION(BlueprintCallable)
	void DeactivateJetpack();
public:
	
	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }
};

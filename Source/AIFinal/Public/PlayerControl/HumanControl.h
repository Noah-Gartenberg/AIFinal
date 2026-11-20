// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HumanControl.generated.h"

struct FInputActionValue;
class UInputAction;
class UAcControlsAddOnPossess;
class UCameraComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter,Log,All);

/**
 * @author Noah Gartenberg
 * Created on: @date 11/20/2026
 * Last modified: @date 11/20/2026
 *
 * This class will handle the basic interaction that the player can do while human, and also enable interaction
 *
 * Much functionality is going to be directly from the first person control
 *
 * Player character has:
 * - movement & look
 * - always on flight mode unless walking in ship (in which case gravity changes)
 * - flight
 * - blow torch/soldering iron (on use, can burn enemies, and can repair ship, costs fusable material)
 * - grappling hook (press button, press again to cancel --- hook point as far away as possible and pull player in --- push player back on fire)
 * - anchor (heavy electro magnet that makes it so player is essentially grappel hooked to something at a low enough force that their jetpack pulls them away)
 */
UCLASS(Blueprintable,BlueprintType,Abstract)
class AIFINAL_API AHumanControl : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	/** controls */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UAcControlsAddOnPossess* ControlBindingComponent;

protected:
	// --- Input actions ---
	
	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* FlyUpDownAction;

	// UPROPERTY(EditAnywhere,Category="Input")
	// UInputAction* RunAction;

	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* CrouchAction;
	
	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* LookAction;

	//interactions/stop interactions
	/*UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* InteractAction;

	//put on moving object to 
	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* AnchorAction;

	//grapple hook and pull self to object in distance
	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* GrappleHookAction;

	//welding/main weapon handheld, + fix things (sorry nerdy people)
	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* WeldingAction;

	//--- ACTION to level out in 3D space/right orientation
	UPROPERTY(EditAnywhere,Category="Input")
	UInputAction* LevelOutAction;*/

protected:
	// --- actual functionality methods ---
	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Called from input actions for flight input */
	void FlightStartInput(const FInputActionValue& Value);
	//void FlightEndInput(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable,Category="Input")
	virtual void AddMove(double RightMove, double ForwardMove);

	/**
	 * Moves up or down
	 * @param UpOrDown Sign of int is where if moving up or down
	 */
	UFUNCTION(BlueprintCallable,Category="Input")
	virtual void AddFlight(float UpOrDown);

	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void AddLook(double Yaw, double Pitch);
	
public:
	// Sets default values for this character's properties
	AHumanControl();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }
};

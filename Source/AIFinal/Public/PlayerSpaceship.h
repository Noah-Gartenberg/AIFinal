// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enums/ShipPowerStatus.h"
#include "GameFramework/Pawn.h"
#include "Interfaces/PawnHasIMC.h"
#include "Structs/ShipStateFactoryRow.h"
#include "PlayerSpaceship.generated.h"

class UShipDriftState;
class UShipBoostState;
class UShipStateBase;
struct FInputActionValue;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
/**
 * This class will represent the spaceship as it will exist eventually, but as the wrapper for all
 * the different features.
 *
 * Otherwise, it should mainly function as a state machine. Most ship functionality should execute on the
 * individual ship states. The ship states should calculate the Goal Forward Forces, and tell the engines how much force to try to apply
 *
 * The state components will need to be created from a data table of StateNames and ShipStateData DataAssets
 *
 * The engine components should be the ones to actually calculate how much force to apply, and how to transform the throttle to current force
 *
 * It has a few different damageable sections:
 * - outer airlock door (when destroyed, can not open or close via interaction until repaired)
 * - countermeasures electric panel (when destroyed, can not deploy)
 * - Weapons electric panel (when destroyed, can not deploy)
 * - When engine destroyed, lose the forces it provides
 * - Hull --- drops to zero health and game over --- but has shields
 */
UCLASS(Abstract,Blueprintable,BlueprintType)
class AIFINAL_API APlayerSpaceship : public APawn, public IPawnHasIMC
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category="Components", meta = (AllowPrivateAccess = "true"))
	UPawnMovementComponent* Movement;

	//checking for collision, and applying damage
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta = (AllowPrivateAccess="true"))
	UActorComponent* FastMovementCollision;

	//fast moving camera
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta = (AllowPrivateAccess="true"))
	UCameraComponent* Camera;

	//fast moving spring arm
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta = (AllowPrivateAccess="true"))
	USpringArmComponent* SpringArm;

public:
	// Sets default values for this pawn's properties
	APlayerSpaceship();

protected:
	// --- Ship State Related ---

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Ship State|States")
	UDataTable<FShipStateFactoryRow>* StateTypeDataTable;
	

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|Throttle")
	float MaxThrottle;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|Throttle")
	float CurrentThrottle;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Ship State|Throttle")
	float ThrottleChangeStep;
	
	//This variable will need to be renamed if it encompasses a case where power is active, and the
	//ship is not in the player's control
	UPROPERTY(VisibleAnywhere,BlueprintSetter=SetPowerStatus,Category="Ship State|Activation")
	EShipPowerStatus PowerActive = EShipPowerStatus::Activated;

	
public:
	// --- Methods related to the ship state ---
	UFUNCTION(BlueprintCallable)
	void ActivatePower();

	UFUNCTION(BlueprintCallable)
	void DeactivatePower();
	// This is the setter for the method --- if the status is set, and is new, it should trigger the change
	// by calling Deactivate or Activate functions
	UFUNCTION(BlueprintCallable)
	void SetPowerStatus(EShipPowerStatus newStatus);
protected:
	// --- input actions ---
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> ThrottleAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> RollAction;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> SteerAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> BoostAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> DriftAction;

	//hold down fire button, release to shoot
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> LasersAction;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> PowerSwitchAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputMappingContext> InputMapping;
	
private:
	// --- Functions to handle input ---
	
	void ThrottleInput(const FInputActionValue& Value);

	void RollInput(const FInputActionValue& Value);

	void SteerInput(const FInputActionValue& Value);

	//When the state change button (normal --> boost --> drift or drift --> boost) is pressed
	void StateChangePressed();
	void SetShipState(TSubclassOf<UShipStateBase> NewState);
	
	//void TryStartBoost();

	//void TryStartDrift();
	
	void ChargeLasers();

	void TryReleaseLasers();

	void TogglePower();

	float GoalSpeed;
	float SpeedChangeStep;

	void StepSpeedChange();
	
protected:
	// --- State Machine Functionality ---

	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Ship State")
	UDataTable* ShipStateTable;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|State Machine")
	UShipStateBase* CurrentState;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|State Machine")
	UShipStateBase* NormalFlight;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|State Machine")
	UShipBoostState* BoostState;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|State Machine")
	UShipDriftState* DriftState;

	//instantiates all states for the ship states
	//TODO: finish implementing
	UFUNCTION(BlueprintCallable)
	void SetUpStates();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// --- implementing IPawnHasIMC ---
	
	//for adding and removing one own's mapping contexts
	virtual void AddMappingContext(ULocalPlayer* TheLocalPlayer,UInputMappingContext* Context, int Priority = 0) override;
	virtual void RemoveMappingContext(ULocalPlayer* TheLocalPlayer,UInputMappingContext* Context) override;
public:
	//for telling something else to add or remove its mappings
	//exists so other class doesn't need to know the other class's input mapping contexts or priority
	virtual void RemoveMappings(ULocalPlayer* TheLocalPlayer) override;
	virtual void AddMappings(ULocalPlayer* TheLocalPlayer) override;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};

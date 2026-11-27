// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "EnhancedPlayerInput.h"
#include "HealthDelegates.h"
#include "Enums/ShipPowerStatus.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/Pawn.h"
#include "Interfaces/PawnHasIMC.h"
#include "Structs/ShipStateFactoryRow.h"
#include "PlayerSpaceship.generated.h"

class UShipStateBase;
struct FInputActionValue;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

enum EStateTransitionCause
{
	ProgramaticSetting,
	StateExpired,
	ButtonPress
};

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
class AIFINAL_API APlayerSpaceship : public APawn, public IPawnHasImc, public IHealthDelegates
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category="Components", meta = (AllowPrivateAccess = "true"))
	UFloatingPawnMovement* Movement;

	//for the sake of applying forces, this point exists
	//UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta=(AllowPrivateAccess="true"))
	//USceneComponent* PropulsionForceApplicationPosition;
	//--- commented out so can add in blueprint versions ----
	
	//checking for collision, and applying damage
	//UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta = (AllowPrivateAccess="true"))
	//UActorComponent* FastMovementCollision;

	//fast moving camera
	//UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta = (AllowPrivateAccess="true"))
	//UCameraComponent* Camera;
	//
	////fast moving spring arm
	//UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta = (AllowPrivateAccess="true"))
	//USpringArmComponent* SpringArm;

public:
	// Sets default values for this pawn's properties
	APlayerSpaceship();

protected:
	
	
protected:
	// --- Ship State Related ---

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Ship State|States")
	UDataTable* StateTypeDataTable;
	

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|Throttle")
	float MaxThrottle;

	//for setting throttle to ensure that a jump doesn't happen
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|Throttle")
	float GoalThrottle;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|Throttle")
	float CurrentThrottle;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Ship State|Throttle")
	float ThrottleChangeStep;
	
	//This variable will need to be renamed if it encompasses a case where power is active, and the
	//ship is not in the player's control
	UPROPERTY(VisibleAnywhere,BlueprintSetter=SetPowerStatus,Category="Ship State|Activation")
	EShipPowerStatus PowerActive = EShipPowerStatus::Activated;

	//Desired force to be outputed by the engines in this tick
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|Thrust")
	float GoalThrust;
	
	//The amount that the amount of force that the engines (an engine?) can ouptut more or less can change in one tick
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Ship State|Thrust")
	float ThrustChangeStep;

	//The amount of force the engines (an engine singular) should output each tick, currently
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|Thrust")
	float CurrentEngineThrust;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Ship State|Boost",meta=(ClampMin="1"))
	float MaxBoost = 100;

	UPROPERTY(EditAnywhere,BlueprintSetter="SetBoost",Category="Ship State|Boost",meta=(ClampMin="0"))
	float CurrentBoost = 100;

public:
	//preparing setter methods here so can add ui updating calls
	
	// --- Methods related to the ship state ---
	UFUNCTION(BlueprintCallable)
	void ActivatePower();

	UFUNCTION(BlueprintCallable)
	void DeactivatePower();
	
	// This is the setter for the method --- if the status is set, and is new, it should trigger the change
	// by calling Deactivate or Activate functions
	UFUNCTION(BlueprintCallable)
	void SetPowerStatus(EShipPowerStatus newStatus);

	//This method needs to set the throttle value, tell the current state about the change
	// in case it matters, and set the throttle as the goal and have it step over input time
	UFUNCTION(BlueprintCallable)
	void SetThrottle(float NewThrottle);

	UFUNCTION(BlueprintCallable)
	void SetShipState(int NewShipStateIndex);

	UFUNCTION(BlueprintCallable)
	void TogglePower();

	UFUNCTION(BlueprintCallable)
	void SetBoost(float NewBoost);
	
	UFUNCTION(BlueprintCallable)
	void AdjustBoost(float DeltaBoost);

	//will set the current throttle immediately, but not the goal throttle
	//will step back to goal throttle --- using this method for UI updates
	UFUNCTION(BlueprintCallable)
	void SetCurrentThrottleImmediate(float NewThrottle);

	//will set the goal throttle and eventually because ii will step to it, also the current throttle
	UFUNCTION(BlueprintCallable)
	void SetGoalThrottle(float NewGoalThrottle);
protected:
	UFUNCTION()
	void ThrustForceStep();
	//This function will adjust the throttle automatically if something outside of the player sets the throttle 
	UFUNCTION()
	void ThrottleStep();
private:
	//finds index of next state in array
	int FindNextStateIndex(EStateTransitionCause TransitionCause);
	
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
	
	//void TryStartBoost();

	//void TryStartDrift();
	
	void ChargeLasers();

	void TryReleaseLasers();

protected:
	// --- State Machine Functionality ---

	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Ship State")
	UDataTable* ShipStateTable;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|State Machine")
	TArray<UShipStateBase*> ShipStateList;
	
	//index of current state
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Ship State|State Machine")
	int CurrentState;
	
	//instantiates all states for the ship states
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
	//virtual uint32 BindInputAction(const UInputAction* InputAction, ETriggerEvent EventTrigger,
	//                               TScriptInterface<IControllerPawnInitializable>& Object, TDelegate<void(const FInputActionInstance&)>::TMethodPtr<
	//                               IControllerPawnInitializable> BoundMethod) override;
	virtual void UnbindInputAction(uint32 BindingIndex) override;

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
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/Da_ShipStateData.h"
#include "UObject/Object.h"
#include "ShipStateBase.generated.h"

class UDa_ShipStateData;
/**
 * This class should provide an abstract base class for each ship state
 * These states will all assume that if their methods are getting called,
 * then the player has control of the ship
 *
 *
 * The ship states define different ship states of being, right now being
 * -- normal,
 * -- boost,
 * -- drift
 *
 * These are based on star wars squadrons
 * In time, I expect to add more, and each of these should be mutually exclusive with each other
 *
 * A function being a state implies the following:
 * 1) It is mutually exclusive with other states
 * 2) It being active will have a major impact on how the ship should move and feel to control
 * 3*) It has some kind of unique effect on player resources within the ship
 *
 *		*technically this bullet point is not a requirement per se, since this was based on Star Wars Squadrons spaceships,
 *		those had power allotment which would affect amounts of resources, but not necessarily actual flight,
 *		similar to how the throttle affects fligh but is not itself defining how the ship flies any differently
 *
 *	These states will not be applying forces, that's on the state machine/ship
 */
UCLASS(Blueprintable,BlueprintType)
class AIFINAL_API UShipStateBase : public UObject
{
	GENERATED_BODY()
public:
	UShipStateBase();
	//must set ShipStateData and the start state time
	explicit UShipStateBase(UDa_ShipStateData* ShipStateData);

	//checks to see if the data asset is null and if so, throws an error? Emits a warning?
	bool NullDataAssetCheck() const;

protected:
	
	
	// --- common state ---
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="State")
	TObjectPtr<UDa_ShipStateData> ShipStateData;

	//When the state was entered
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="State")
	double StartStateTimeInSeconds = -1;

	// --- common methods ---
public:
	void SetDataAsset(UDa_ShipStateData* NewAsset);
	
	//Getters for data from data asset
	
	UFUNCTION(BlueprintCallable)
	virtual FName GetShipName() const;

	UFUNCTION(BlueprintCallable)
	virtual float GetBoostResourceChangePerTick() const;
	
	UFUNCTION(BlueprintCallable)
	virtual float GetMinThrottleAmount() const {return ShipStateData->MinThrottleAmount;}

	UFUNCTION(BlueprintCallable)
	virtual float GetMaxThrust() const {return ShipStateData->MaxForwardThrust;}

	//Ostensibly 0
	UFUNCTION(BlueprintCallable)
	virtual float GetMinThrust() const {return ShipStateData->MinForwardThrust;}

	//get state to switch to on button press (ex: Normal-->Boost | Boost --> Drift)
	UFUNCTION(BlueprintCallable)
	virtual FName GetButtonPressStateTransition() const;

	//get state to switch to on expiration (ex: Boost --> Normal | Drift --> Normal)
	UFUNCTION(BlueprintCallable)
	virtual FName GetExpirationStateTransition() const;

	/**
	 * Returns the normalized corresponding thrust in this state for the inputted normalized current throttle value
	 * Normalized meaning between 0 & 1, but really, it can go past 1, so long as the value inputted is prepared for
	 * and assumed to be relative to the range of standard values
	 * @param CurrentThrottle 
	 * @return 
	 */
	UFUNCTION(BlueprintCallable)
	virtual float GetNormalizedThrustForThrottle(float CurrentThrottle) const;

	/**
	 * Returns the normalized corresponding steering angles in this state for the inputted normalized current input values
	 * Normalized meaning between 0 & 1, but really, it can go past 1, so long as the value inputted is prepared for
	 * and assumed to be relative to the range of standard values
	 * @param PitchInput
	 * @param RollInput
	 * @param YawInput
	 * @return 
	 */
	UFUNCTION(BlueprintCallable)
	virtual FVector GetNormalizedSteeringAngle(float PitchInput, float RollInput, float YawInput) const;

	/**
	 * Returns the normalized corresponding steering angle in this state for the inputted normalized current input values
	 * Normalized meaning between 0 & 1, but really, it can go past 1, so long as the value inputted is prepared for
	 * and assumed to be relative to the range of standard values
	 * @param RollInput 
	 * @return 
	 */
	UFUNCTION(BlueprintCallable)
	float GetNormalizedRollAngle(float RollInput) const;

	/**
	 * Returns the normalized corresponding steering angle in this state for the inputted normalized current input values
	 * Normalized meaning between 0 & 1, but really, it can go past 1, so long as the value inputted is prepared for
	 * and assumed to be relative to the range of standard values
	 * @param PitchInput 
	 * @return 
	 */
	UFUNCTION(BlueprintCallable)
	float GetNormalizedPitchAngle(float PitchInput) const;

	/**
	 * Returns the normalized corresponding steering angle in this state for the inputted normalized current input values
	 * Normalized meaning between 0 & 1, but really, it can go past 1, so long as the value inputted is prepared for
	 * and assumed to be relative to the range of standard values
	 * @param YawInput 
	 * @return 
	 */
	UFUNCTION(BlueprintCallable)
	float GetNormalizedYawAngle(float YawInput) const;


	/**
	 * Returns the magnitude of drag that should be applied against movement in this state
	 * @return 
	 */
	UFUNCTION(BlueprintCallable)
	virtual FVector GetDrag(UStaticMeshComponent* PhysicsComponent, float DragCoefficient, FVector TurningAngleRadians);

public:
	
	// --- functionality common that will need to be overridden
	
	/**
	 * returns true if the state has expired,in which case a state transition must occur
	 * @param BoostRemaining The remaining amount of boost --- conditional for continuing some states
	 * @return true if the state has expired, false otherwise
	 */
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	bool CheckForStateExpired(float BoostRemaining);
	
	/**
	 * The functionality to execute on transitioning into the state
	 * @param MovementComponent The movement component from the Ship
	 */
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void OnStateEnter(UPawnMovementComponent* MovementComponent);

	/**
	 * The functionality to execute on transitioning out of the state
	 * @param MovementComponent The movement component from the Ship
	 */
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void OnStateExit(UPawnMovementComponent* MovementComponent);

	/**
	 * This function registers a change in the throttle and responds to it
	 * Neecessary to ensure that can exit boost when pull down on throttle
	 * @param NewThrottleValue The new value of the throttle
	 */
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void ThrottleInput(float NewThrottleValue);

	/**
	 * A function to register and handle steering input
	 * Probably won't be used often so deprecating for right now
	 * @param Pitch 
	 * @param Yaw
	 * @deprecated 
	 */
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void SteerInput(float Pitch, float Yaw);

	/**
	 * A function to register and handle roll input (tilt ship to do a barrell roll)
	 * Probably won't be used often so deprecating for right now
	 * @param Roll
	 * @deprecated 
	 */
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void RollInput(float Roll);
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Da_ShipStateData.generated.h"

/**
 * These data assets will contain common data for the ship states
 */
UCLASS(Blueprintable)
class AIFINAL_API UDa_ShipStateData : public UDataAsset
{
	GENERATED_BODY()

public:
	
	//The name of the ship state
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName ShipStateName;

	//State to transition to automatically on the switch state button press (ex: boost --> drift)
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	FName TransitionToStateOnButtonPress;

	//State to transition to automatically when the state's time elapses (ex: boost --> normal)
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	FName TransitionToStateOnExpiration;
	
	//Amount of boost to reserve
	//0 if doesn't matter
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MinBoostResourceRequired = 0;
	
	//The boost resource change per tick
	//To change to encompass more resources, will probably change to a map<Resource,Amount> or something
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float BoostResourceChangePerTick;

	//Length of timer to end timer; if -1, then it will be infinite and not have a timer, and only change on other conditions, not time
	//otherwise, should change state after the time elapses and the timer is up elapses
	//
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	double MaxTimeInState = -1;
	
	//The maximum forward forces the player can apply
	//unsure if pawn movement component will handle this
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MaxForwardThrust;

	//The maximum forward forces the player can apply
	//unsure if pawn movement component will handle this
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MinForwardThrust = 0;

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float StateForwardsDragApproximation;

	//The minimum amount of throttle that the state can have
	//the throttle will be grown to that if it is below it
	//if the throttle is above it, nothing will happen
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MinThrottleAmount = 0;


	/**
	 * This curve should store the ways (y axis) that pitch (x), roll (y), and yaw (z) steering changes
	 * as speed increases (x axis). The values in the curve should range depending on how fast the ship is able to turn,
	 * with the highest values being the fastest that the ship is able to turn. Everything should be normalized, including output
	 * So that the steering curve actually controls the steering angle [-1-1][-1-1]
	 */
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UCurveFloat* SpeedSteeringCurve;

	/**
	 * This curve should store the normalized value of the speed corresponding to the max and min speed values of the state
	 * from zero to 1 on the y axis [0-1][0-1]
	 */
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UCurveFloat* ThrottleSpeedCurve;
};

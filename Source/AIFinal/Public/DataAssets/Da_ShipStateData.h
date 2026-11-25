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

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float StateForwardsDrag;

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float StateAngularDrag;

	//The minimum amount of throttle that the state can have
	//the throttle will be grown to that if it is below it
	//if the throttle is above it, nothing will happen
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MinThrottleAmount = 0;
	
	//The curve to calculate how steering changes as the throttle changes
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UCurveFloat* ThrottleAbsoluteValueSteeringAngleCurve;

	//the curve to calculate how speed changes as the throttle changes
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UCurveFloat* ThrottleSpeedCurve;

	//the curve to determine how roll should change when the player uses abilities
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UCurveFloat* ThrottleRollAngleCurve;

	//the drag that should push back on the player's ship
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UCurveFloat* ThrottleBackwardsDragCurve;
};

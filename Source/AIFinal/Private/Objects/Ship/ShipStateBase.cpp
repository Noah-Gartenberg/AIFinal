// Fill out your copyright notice in the Description page of Project Settings.


#include "Objects/Ship/ShipStateBase.h"

#include "DataAssets/Da_ShipStateData.h"

UShipStateBase::UShipStateBase(UDa_ShipStateData* ShipStateData)
{
	this->ShipStateData = ShipStateData;
}

float UShipStateBase::GetGoalForwardsForcePerEngine(float NormalizedThrustInput) const
{
	return ShipStateData->ThrottleSpeedCurve->GetFloatValue(NormalizedThrustInput);
}

float UShipStateBase::GetRollAmount(float NormalizedRollInput) const
{
	return ShipStateData->ThrottleRollCurve->GetFloatValue(NormalizedRollInput);
}

FVector2D UShipStateBase::GetSteeringMultiplier(float NormalizedPitchInput, float NormalizedYawInput) const
{
	return FVector2D(
		ShipStateData->ThrottleSteeringCurve->GetFloatValue(NormalizedPitchInput),
		ShipStateData->ThrottleSteeringCurve->GetFloatValue(NormalizedYawInput)
		);
}

float UShipStateBase::GetBackwardsDrag() const
{
	return ShipStateData->StateForwardsDrag;
}

float UShipStateBase::GetAngularDrag() const
{
	return ShipStateData->StateAngularDrag;
}


void UShipStateBase::OnStateEnter_Implementation(UPawnMovementComponent* MovementComponent, TArray<UActorComponent*> Engines)
{
	//records the starting time of the given state so that way it can be checked in check for state expired
	StartStateTimeInSeconds = UObject::GetWorld()->GetTimeSeconds();
}

bool UShipStateBase::CheckForStateExpired_Implementation(float BoostRemaining)
{
	//default false ensures that if doesnt' care about boost or time, then it will not exit
	bool ExpirationCalculation = false;
		
	if(ShipStateData->MinBoostResourceRequired > 0) 
	{
		ExpirationCalculation = ExpirationCalculation ||  ShipStateData->MinBoostResourceRequired > BoostRemaining;
	}
	
	//early return if max time in state doesn't matter
	if (ShipStateData->MaxTimeInState > 0)
	{
		ExpirationCalculation = ShipStateData->MaxTimeInState < GetWorld()->GetTimeSeconds() - StartStateTimeInSeconds;
	}
	return ExpirationCalculation;
}

void UShipStateBase::OnStateExit_Implementation(UPawnMovementComponent* MovementComponent, TArray<UActorComponent*> Engines)
{
	StartStateTimeInSeconds = -1;
}

void UShipStateBase::ThrottleInput_Implementation(float NewThrottleValue)
{
	//starts trying to ramp up force in pawn movement component to get to goal force
}

void UShipStateBase::SteerInput_Implementation(float Pitch, float Yaw)
{
	//start building torque?
}

void UShipStateBase::RollInput_Implementation(float Roll)
{
	//apply torque here?
}




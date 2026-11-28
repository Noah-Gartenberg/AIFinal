// Fill out your copyright notice in the Description page of Project Settings.


#include "Objects/Ship/ShipStateBase.h"
#include "AIFinal.h"
#include "DataAssets/Da_ShipStateData.h"

UShipStateBase::UShipStateBase()
{
	ShipStateData = nullptr;
}

UShipStateBase::UShipStateBase(UDa_ShipStateData* ShipStateData)
{
	if (ShipStateData == nullptr) return;
	this->ShipStateData = ShipStateData;
}

bool UShipStateBase::NullDataAssetCheck() const
{
	if (ShipStateData == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("ShipStateData is null"));
		return true;
	}
	return false;
}

void UShipStateBase::SetDataAsset(UDa_ShipStateData* NewAsset)
{
	if (NewAsset == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("New Asset is null"));
		return;
	}
	this->ShipStateData = NewAsset;
}

FName UShipStateBase::GetShipName() const
{
	if (NullDataAssetCheck()) return FName();
	return ShipStateData->ShipStateName;
}

float UShipStateBase::GetBoostResourceChangePerTick() const
{
	if (NullDataAssetCheck()) return 0;
	return ShipStateData->BoostResourceChangePerTick;
}

FName UShipStateBase::GetButtonPressStateTransition() const
{
	if (NullDataAssetCheck()) return FName("ERROR");
	return ShipStateData->TransitionToStateOnButtonPress;
}

FName UShipStateBase::GetExpirationStateTransition() const
{
	if (NullDataAssetCheck()) return FName("ERROR");
	return ShipStateData->TransitionToStateOnExpiration;
}

float UShipStateBase::GetNormalizedThrustForThrottle(float CurrentThrottle) const
{
	if (NullDataAssetCheck()) return 0;

	return ShipStateData->ThrottleSpeedCurve->GetFloatValue(CurrentThrottle);
}

FVector UShipStateBase::GetNormalizedSteeringAngle(float PitchInput,float RollInput, float YawInput) const
{
	if (NullDataAssetCheck()) return FVector();

	return FVector(
		GetNormalizedPitchAngle(PitchInput),
		GetNormalizedRollAngle(RollInput),
		GetNormalizedYawAngle(YawInput)
		);
}

float UShipStateBase::GetNormalizedRollAngle(float RollInput) const
{
	if (NullDataAssetCheck()) return 0;
	return ShipStateData->SpeedSteeringCurve->GetFloatValue(RollInput);
}

float UShipStateBase::GetNormalizedPitchAngle(float PitchInput) const
{
	if (NullDataAssetCheck()) return 0;
	return ShipStateData->SpeedSteeringCurve->GetFloatValue(PitchInput);
}

float UShipStateBase::GetNormalizedYawAngle(float YawInput) const
{
	if (NullDataAssetCheck()) return 0;
	return ShipStateData->SpeedSteeringCurve->GetFloatValue(YawInput);
}

FVector UShipStateBase::GetDrag(UStaticMeshComponent* PhysicsComponent, float DragCoefficient, FVector TurningAngleRadians)
{
	if (NullDataAssetCheck()) return FVector();
	FVector Velocity = PhysicsComponent->GetOwner()->GetVelocity();
	float Coefficient = ShipStateData->StateForwardsDragApproximation * DragCoefficient;
	float X = FMath::Sign(Velocity.X) * Coefficient;
	float Y = FMath::Sign(Velocity.Y) * Coefficient;
	float Z = FMath::Sign(Velocity.Z) * Coefficient;
	//invert direction of 
	return FVector(X, Y, Z);
}

void UShipStateBase::OnStateEnter_Implementation(UPawnMovementComponent* MovementComponent)
{
	//records the starting time of the given state so that way it can be checked in check for state expired
	StartStateTimeInSeconds = GetWorld()->GetTimeSeconds();
}

bool UShipStateBase::CheckForStateExpired_Implementation(float BoostRemaining)
{
	if (NullDataAssetCheck()) return true;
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

void UShipStateBase::OnStateExit_Implementation(UPawnMovementComponent* MovementComponent)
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




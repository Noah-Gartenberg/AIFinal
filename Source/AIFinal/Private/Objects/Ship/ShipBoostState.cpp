// Fill out your copyright notice in the Description page of Project Settings.


#include "Objects/Ship/ShipBoostState.h"

bool UShipBoostState::CheckForStateExpired_Implementation(float BoostRemaining)
{
	return CaughtDownInputOnThrottle || Super::CheckForStateExpired_Implementation(BoostRemaining);
}

void UShipBoostState::ThrottleInput_Implementation(float NewThrottleValue)
{
	Super::ThrottleInput_Implementation(NewThrottleValue);

	if (NewThrottleValue <= ExitStateThrottleThreshold)
	{
		CaughtDownInputOnThrottle = true;
	}
}

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ShipStateBase.h"
#include "ShipBoostState.generated.h"

/**
 * This class represents the boost state for the ship
 *
 * It has lower manueverability, and higher top speeds, and less drag
 * Most of that can be done in data
 *
 * One method that needs overriding is the CheckForStateExpired and the Throttle input,
 * as the state should exit if the player pulls back too far on the throttle
 */
UCLASS(Blueprintable,BlueprintType)
class AIFINAL_API UShipBoostState : public UShipStateBase
{
	GENERATED_BODY()
private:
	//This is the condition upon which boost should exit the state --- when the value is true --- because the user
	//has gotten downward input on the throttle that's above the threshold
	UPROPERTY(VisibleAnywhere)
	bool CaughtDownInputOnThrottle = false;

	//Anything above 1 will of course exit, so I should know that
	UPROPERTY(EditAnywhere,BlueprintReadOnly,meta=(ClampMin="-1.0",ClampMax="1.0"))
	float ExitStateThrottleThreshold = -0.75;
	
public:
	//in this class, the method needs to exit if the player pulls down on the throttle enough
	virtual bool CheckForStateExpired_Implementation(float BoostRemaining) override;

	virtual void ThrottleInput_Implementation(float NewThrottleValue) override;
};

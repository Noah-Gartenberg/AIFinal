// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ShipStateBase.h"
#include "ShipDriftState.generated.h"

/**
 * This class will implement drifting functionality
 *
 * It mainly needs to override the angular drag value, in theory, and cut the power...
 */
UCLASS(Blueprintable,BlueprintType)
class AIFINAL_API UShipDriftState : public UShipStateBase
{
	GENERATED_BODY()
protected:
	FVector CalculateCentripetalForce(UStaticMeshComponent* PhysicsComponent, FVector TurningAngleRadians);
public:
	virtual FVector GetDrag(UStaticMeshComponent* PhysicsComponent, float DragCoefficient, FVector TurningAngleRadians) override;
};

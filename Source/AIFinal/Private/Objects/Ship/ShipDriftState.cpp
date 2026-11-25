// Fill out your copyright notice in the Description page of Project Settings.


#include "Objects/Ship/ShipDriftState.h"

FVector UShipDriftState::CalculateCentripetalForce()
{
	return FVector();
}

FVector UShipDriftState::GetBackwardsDrag()
{
	return Super::GetBackwardsDrag() + CalculateCentripetalForce();
}

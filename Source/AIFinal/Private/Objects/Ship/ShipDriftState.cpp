// Fill out your copyright notice in the Description page of Project Settings.


#include "Objects/Ship/ShipDriftState.h"

float UShipDriftState::CalculateCentripetalForce()
{
	return 0;
}

float UShipDriftState::GetBackwardsDrag() const
{
	return Super::GetBackwardsDrag() + CalculateCentripetalForce();
}

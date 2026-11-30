// Fill out your copyright notice in the Description page of Project Settings.


#include "ShipProjectile.h"


// Add default functionality here for any IShipProjectile functions that are not pure virtual.
UNiagaraSystem* IShipProjectile::GetProjectileParticle()
{
	return nullptr;
}

float IShipProjectile::GetHitDamageValue(float ChargeTime)
{return 0.0f;}

float IShipProjectile::GetDamageRadiusValue(float ChargeTime)
{
	return 0;
}

float IShipProjectile::GetLiveDistanceValue(float ChargeTime)
{
	return 0;
}

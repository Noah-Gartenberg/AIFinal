// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Niagara/Classes/NiagaraSystem.h"
#include "ShipProjectile.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProjectileExplode);


// This class does not need to be modified.
UINTERFACE()
class UShipProjectile : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class AIFINAL_API IShipProjectile
{
	GENERATED_BODY()
public:
	UFUNCTION()
	virtual UNiagaraSystem* GetProjectileParticle();
	UFUNCTION()
	virtual float GetHitDamageValue(float ChargeTime);
	UFUNCTION()
	virtual float GetDamageRadiusValue(float ChargeTime);
	UFUNCTION()
	virtual float GetLiveDistanceValue(float ChargeTime);
	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
};

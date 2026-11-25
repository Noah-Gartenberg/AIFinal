// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "ShipPowerStatus.generated.h"

/**
 * This enum enables setting statuses for the ship's powered status, in case I want to do
 * anything with the ability to make the player lose control without shutting down the ship,
 * in a way that would bypass the current ShipState without having to store what it was
 *
 * Deactivated implies the ship is powered off. Therefore,the player can not control it
 * Activated implies the ship is powered on and that the player can control it.
 */
UENUM(BlueprintType)
enum class EShipPowerStatus : uint8
{
	Deactivated UMETA(DisplayName="Deactivated"),
	Activated UMETA(DisplayName="Activated"),
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "Engine/DataAsset.h"
#include "DaSpaceShipDataAsset.generated.h"

class UCurveVector;
/**
 * This data asset will contain data I'll need frequently that shows up in the spaceship, that affects how the spaceship functions
 * in a way that is agnostic of flight mode
 */
UCLASS(BlueprintType)
class AIFINAL_API UDaSpaceShipDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="States")
	UDataTable* StateTypeDataTable;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Throttle")
	float MaxThrottle;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Throttle")
	float ThrottleChangeStep;

	//The amount that the amount of force that the engines (an engine?) can ouptut more or less can change in one tick
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Thrust")
	float ThrustChangeStep;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Boost",meta=(ClampMin="1"))
	float MaxBoost = 100;

	// --- input actions ---
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> ThrottleAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> RollAction;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> SteerAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> BoostAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> DriftAction;

	//hold down fire button, release to shoot
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> LasersAction;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputAction> PowerSwitchAction;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Input")
	TObjectPtr<UInputMappingContext> InputMapping;

	/**
	 * Curve Converts a normalized float value (0-1) into speed
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Control")
	TObjectPtr<UCurveFloat> ThrottleToSpeed;

	/**
	 * Curve Converts a normalized float value (-1-1) into steering capability
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Control")
	TObjectPtr<UCurveFloat> SpeedToSteeringInRadians;

	/**
	 * A coefficient to multiply by the calculated drag of the base ship state class
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Drag")
	float DragCoefficient;
};

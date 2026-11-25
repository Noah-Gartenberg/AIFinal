// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "HealthChangeEventArgs.generated.h"

/**
 * This struct represents the common argument values for a struct that is reacting to a change in health
 * for an event
 */
USTRUCT()
struct FHealthChangeEventArgs
{
	GENERATED_BODY()
public:
	float MaxHealth;
	float CurrentHealth;
	//positive means health gained, negative means health lost
	float HealthChangeAmt;

public:
	FHealthChangeEventArgs() : FHealthChangeEventArgs(100,100,0){}
	FHealthChangeEventArgs(float MaxHealth, float CurrentHealth, float DamageTaken) :
	MaxHealth(MaxHealth), CurrentHealth(CurrentHealth), HealthChangeAmt(DamageTaken){};
	
	UFUNCTION(BlueprintCallable)
	float GetHealthAsPercent() const {return CurrentHealth/MaxHealth;}
	
};

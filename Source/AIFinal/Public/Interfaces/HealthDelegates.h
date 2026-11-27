// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Structs/HealthChangeEventArgs.h"
#include "UObject/Interface.h"
#include "HealthDelegates.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthChanged, AActor*, Changed, AActor*, Changer, FHealthChangeEventArgs, Args);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnKilled, AActor*, Killed, AActor*, Killer, FHealthChangeEventArgs, Args);

// This class does not need to be modified.
UINTERFACE(Blueprintable,BlueprintType)
class UHealthDelegates : public UInterface
{
	GENERATED_BODY()
};

/**
 * This class stores methods for getting access to delegates for the health system, from an object having its health changed or destroyed
 * Should not be applied to components the same way
 */
class AIFINAL_API IHealthDelegates
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual FOnHealthChanged& GetOnHealthChanged() = 0;
	virtual FOnKilled& GetOnKilled() = 0;
};

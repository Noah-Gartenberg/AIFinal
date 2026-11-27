// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ControllerPawnInitializable.generated.h"

struct FInputActionInstance;
class UInputMappingContext;
// This class does not need to be modified.
UINTERFACE()
class UControllerPawnInitializable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class AIFINAL_API IControllerPawnInitializable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void AddMappingContext(const UInputMappingContext* MappingContext, int Priority) {return;}
	UFUNCTION()
	virtual void ReturnToHumanControl(const FInputActionInstance& Value) {return;};
};

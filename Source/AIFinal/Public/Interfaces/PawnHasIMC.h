// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PawnHasIMC.generated.h"

class UInputMappingContext;
class UEnhancedInputLocalPlayerSubsystem;
// This class does not need to be modified.
UINTERFACE(BlueprintType,Blueprintable)
class UPawnHasIMC : public UInterface
{
	GENERATED_BODY()
};

/**
 * This class provides methods for handling adding and removing IMCs
 */
class AIFINAL_API IPawnHasIMC
{
	GENERATED_BODY()

protected:
	// --- error checking: return false if safe, true otherwise
	virtual bool ErrorCheck(UInputMappingContext* Context);
	virtual bool ErrorCheck(int Priority);
	
	//for adding and removing one own's mapping contexts
	virtual void AddMappingContext(ULocalPlayer* TheLocalPlayer,UInputMappingContext* Context, int Priority = 0) {return;}
	virtual void RemoveMappingContext(ULocalPlayer* TheLocalPlayer,UInputMappingContext* Context) {return;}
public:
	//for telling something else to add or remove its mappings
	//exists so other class doesn't need to know the other class's input mapping contexts or priority
	virtual void RemoveMappings(ULocalPlayer* TheLocalPlayer) {return;}
	virtual void AddMappings(ULocalPlayer* TheLocalPlayer) {return;}
public:
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Evolveable.generated.h"

class UChromosome;
// This class does not need to be modified.
UINTERFACE(BlueprintType)
class UEvolveable : public UInterface
{
	GENERATED_BODY()
};

/**
 * This class defines common methods that all actors that have a chromosome should have
 */
class ENEMYAI_API IEvolveable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	//This method should return a pointer to the chromosome of the object
	virtual UChromosome* GetChromosome() const {return nullptr;}

	//This method should set the chromosome --- in some iterations, it should not allow setting the chromosome if it is already set
	virtual void SetChromosome(UChromosome* Chromosome) {};
};

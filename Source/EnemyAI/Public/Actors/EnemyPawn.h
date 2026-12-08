// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Interfaces/Evolveable.h"
#include "EnemyPawn.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyDied,APawn*,DeadPawn,UChromosome*,ChromosomeReference);

/**
 * This class should provide the most basic level of enemy functionality
 */
UCLASS(Blueprintable,BlueprintType)
class ENEMYAI_API AEnemyPawn : public APawn, public IEvolveable
{
	GENERATED_BODY()

protected:
	//Starts off null so that can be set up at runtime by the Enemy system
	UPROPERTY(EditAnywhere,Instanced,BlueprintReadOnly,Category="Chromosome")
	TObjectPtr<UChromosome> Chromosome = nullptr;
public:
	UPROPERTY(BlueprintAssignable,BlueprintCallable)
	FOnEnemyDied OnEnemyDied;
public:
	// Sets default values for this pawn's properties
	AEnemyPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void Destroyed() override;

public:
	// --- IEvolvable functionality ---

	//This method should return a pointer to the chromosome of the object
	virtual UChromosome* GetChromosome() const override;

	//This method should set the chromosome --- in some iterations, it should not allow setting the chromosome if it is already set
	virtual void SetChromosome(UChromosome* InChromosome) override;
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/EnemyPawn.h"
#include "Subsystems/WorldSubsystem.h"
#include "EnemySubsystem.generated.h"

/**
 * This class exists to provide easy access to all enemies in a world to other classes and systems without requiring collecting all of their info again and again and again
 * (UGameplayStatics)
 */
UCLASS(Abstract,Blueprintable,BlueprintType)
class ENEMYAI_API UEnemySubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

private:
	int EnemiesKilledBeforePlayerDamaged;
	int EnemiesDeadSinceLastEvolution;

protected:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Enemies|Selection")
	TSubclassOf<AEnemyPawn> EnemyBaseClass = AEnemyPawn::StaticClass();

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Enemies|Array")
	TArray<AActor*> AllEnemies;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Enemies|Evolution")
	int EnemyDeathEvolutionThreshold;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Enemies|Evolution")
	int BaseNumAttributes = 5;
protected:
	UEnemySubsystem();
private:
	void ResetEnemyAndPlayerDeathDamageTrackingVariables();
	void SetUpAllEnemyChromosomes();
	
protected:
	//this function is used to set up the array of enemies
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	UFUNCTION()
	virtual void OnEnemyDead(APawn* DeadPawn, UChromosome* ChromosomeReference);

	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
public:
	//public right now for access's sake
	UFUNCTION(BlueprintCallable)
	virtual void OnPlayerDied();

	UFUNCTION(BlueprintCallable)
	virtual void OnPlayerDamaged();

	UFUNCTION(BlueprintCallable)
	virtual void TriggerEvolution(bool bPlayerDied);
public:
	/**
	 * Gets references to each chromosome component, and returns them as a map
	 */
	//virtual TArray<UActorComponent*> 
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "EnemySubsystem.generated.h"

/**
 * This class exists to provide easy access to all enemies in a world to other classes and systems without requiring collecting all of their info again and again and again
 * (UGameplayStatics)
 */
UCLASS(Blueprintable,BlueprintType)
class ENEMYAI_API UEnemySubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Enemies|Selection")
	TSubclassOf<APawn> EnemyBaseClass = APawn::StaticClass();

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Enemies|Array")
	TArray<AActor*> AllEnemies;

protected:
	UEnemySubsystem();
protected:
	//this function is used to set up the array of enemies
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

public:
	/**
	 * Gets references to each chromosome component, and returns them as a map
	 */
	//virtual TArray<UActorComponent*> 
};

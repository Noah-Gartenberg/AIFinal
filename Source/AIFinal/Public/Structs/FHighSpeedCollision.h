// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "FHighSpeedCollision.generated.h"

/**
 * This class will store data pertaining to collisions, specifically:
 * 
 */
USTRUCT(BlueprintType)
struct FHighSpeedCollision
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TWeakObjectPtr<AActor> Colliding;
	UPROPERTY()
	TWeakObjectPtr<AActor> Collided;
	UPROPERTY()
	TArray<USceneComponent*> HitComponentsInCollided;
	UPROPERTY()
	FVector CollidingActorVelocity;
	UPROPERTY()
	FVector CollidedActorVelocity;
	UPROPERTY()
	float CollidingActorMass;
	UPROPERTY()
	float CollidedActorMass;

public:
	FHighSpeedCollision();
	FHighSpeedCollision(AActor* Colliding, AActor* Collided, const TArray<USceneComponent*>& HitComponentsInCollided,
		const FVector& CollidingActorVelocity, const FVector& CollidedActorVelocity, const float CollidingActorMass, const float CollidedActorMass);

	//velocities can be gotten via method calls
	FHighSpeedCollision(AActor* Colliding, AActor* Collided, const TArray<USceneComponent*>& HitComponentsInCollided,
		const float CollidingActorMass, const float CollidedActorMass);

	//bare minimum constructor to get most needed info
	FHighSpeedCollision(AActor* Colliding, AActor* Collided, const float CollidingActorMass, const float CollidedActorMass);
};

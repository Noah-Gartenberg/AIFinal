// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Structs/FHighSpeedCollision.h"
#include "AcDamagerList.generated.h"

/**
 * This class will provide behavior to create a list of all collisions with other actors/other actors with its parent
 * This will enable damage dealing in the Predictive Speed Collision class
 *
 * Should only record collisions other objects do to it --- if what it does to other objects is recorded, then that's double the recordings to loop through
 * and those should be handled at the end of the tick
 *
 * Correction --- being sorted doesn't matter if it gets cleared immediately in the next tick, and so storing time doesn't matter either
 */
UCLASS(Blueprintable,BlueprintType,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AIFINAL_API UAcDamagerList : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UAcDamagerList();
protected:
	UPROPERTY(VisibleAnywhere)
	TArray<FHighSpeedCollision> Collisions;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	void RecordCollision(const FHighSpeedCollision& Collision);
	void RecordCollision(AActor* Colliding, AActor* Collided, const TArray<USceneComponent*>& HitComponentsInCollided,
		const FVector& CollidingActorVelocity, const FVector& CollidedActorVelocity, const float CollidingActorMass, const float CollidedActorMass);
	void RecordCollision(AActor* Colliding, AActor* Collided, const TArray<USceneComponent*>& HitComponentsInCollided,
		const float CollidingActorMass, const float CollidedActorMass);
	void RecordCollision(AActor* Colliding, AActor* Collided, const float CollidingActorMass, const float CollidedActorMass);

	TArray<FHighSpeedCollision> PopAllCollisionsFromPastFrames(bool ShouldClear);

	bool HasCollisions() const {return Collisions.Num() > 0;}
};

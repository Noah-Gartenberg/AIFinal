// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ShipComponents/AcDamagerList.h"


// Sets default values for this component's properties
UAcDamagerList::UAcDamagerList()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	Collisions = TArray<FHighSpeedCollision>();
	// ...
}


// Called when the game starts
void UAcDamagerList::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UAcDamagerList::RecordCollision(const FHighSpeedCollision& Collision)
{
	Collisions.Add(Collision);
}

void UAcDamagerList::RecordCollision(AActor* Colliding, AActor* Collided,
	const TArray<USceneComponent*>& HitComponentsInCollided, const FVector& CollidingActorVelocity,
	const FVector& CollidedActorVelocity, float CollidingActorMass, float CollidedActorMass)
{
	RecordCollision(FHighSpeedCollision(Colliding, Collided, HitComponentsInCollided,CollidingActorVelocity,
		CollidedActorVelocity,CollidingActorMass,CollidedActorMass));
}

void UAcDamagerList::RecordCollision(AActor* Colliding, AActor* Collided,
	const TArray<USceneComponent*>& HitComponentsInCollided, float CollidingActorMass, float CollidedActorMass)
{
	RecordCollision(FHighSpeedCollision(Colliding, Collided, HitComponentsInCollided,CollidingActorMass,CollidedActorMass));
}

void UAcDamagerList::RecordCollision(AActor* Colliding, AActor* Collided, float CollidingActorMass,
	float CollidedActorMass)
{
	RecordCollision(FHighSpeedCollision(Colliding,Collided,CollidingActorMass,CollidedActorMass));
}

TArray<FHighSpeedCollision> UAcDamagerList::PopAllCollisionsFromPastFrames(bool ShouldClear)
{
	TArray<FHighSpeedCollision> CollisionsCopy = TArray<FHighSpeedCollision>(Collisions);
	if (ShouldClear)
	{
		Collisions.Empty();
	}
	return TArray<FHighSpeedCollision>(CollisionsCopy);
}



// Fill out your copyright notice in the Description page of Project Settings.


#include "Structs/FHighSpeedCollision.h"

FHighSpeedCollision::FHighSpeedCollision() : Colliding(nullptr), Collided(nullptr),HitComponentsInCollided(TArray<USceneComponent*>()),CollidingActorVelocity(FVector::Zero()),
CollidedActorVelocity(FVector::Zero()),CollidingActorMass(0),CollidedActorMass(0)
{
}

FHighSpeedCollision::FHighSpeedCollision(AActor* Colliding, AActor* Collided,
                                         const TArray<USceneComponent*>& HitComponentsInCollided, const FVector& CollidingActorVelocity, const FVector& CollidedActorVelocity,
                                         const float CollidingActorMass, const float CollidedActorMass)
{
	this->Colliding = MakeWeakObjectPtr(Colliding);
	this->Collided = Collided;
	if (HitComponentsInCollided.Num() > 0)
	{
		this->HitComponentsInCollided = HitComponentsInCollided;
	}
	this->CollidingActorVelocity = CollidingActorVelocity;
	this->CollidedActorVelocity = CollidedActorVelocity;
	this->CollidingActorMass = CollidingActorMass;
	this->CollidedActorMass = CollidedActorMass;
}

FHighSpeedCollision::FHighSpeedCollision(AActor* Colliding, AActor* Collided,
	const TArray<USceneComponent*>& HitComponentsInCollided, const float CollidingActorMass,
	const float CollidedActorMass)
{
	this->Colliding = MakeWeakObjectPtr(Colliding);
	this->Collided = Collided;
	if (HitComponentsInCollided.Num() > 0)
	{
		this->HitComponentsInCollided = HitComponentsInCollided;
	}
	this->CollidingActorVelocity = Colliding != nullptr ? Colliding->GetVelocity() : FVector::ZeroVector;
	this->CollidedActorVelocity = Collided != nullptr ? Collided->GetVelocity() : FVector::ZeroVector;
	this->CollidingActorMass = CollidingActorMass;
	this->CollidedActorMass = CollidedActorMass;
}

FHighSpeedCollision::FHighSpeedCollision(AActor* Colliding, AActor* Collided, const float CollidingActorMass,
	const float CollidedActorMass)
{
	this->Colliding = MakeWeakObjectPtr(Colliding);
	this->Collided = Collided;
	HitComponentsInCollided = TArray<USceneComponent*>();
	this->CollidingActorVelocity = Colliding != nullptr ? Colliding->GetVelocity() : FVector::ZeroVector;
	this->CollidedActorVelocity = Collided != nullptr ? Collided->GetVelocity() : FVector::ZeroVector;
	this->CollidingActorMass = CollidingActorMass;
	this->CollidedActorMass = CollidedActorMass;
}

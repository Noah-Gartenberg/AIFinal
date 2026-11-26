// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Structs/FHighSpeedCollision.h"
#include "Ac_Predictive_Speed_Collision.generated.h"


class UAcDamagerList;
/**
 * This awfully named class exists to check for predictively check for collision in the direction that the player is moving and then deal damage
 * if there is a collision. Said collision will then apply an impulse force to bounce the player on impact, depending on how glancing the impact is.
 *
 * Each tick, check acceleration and if there are any sudden spikes, apply damage.
 * Each tick, check Velocity and use that to spherecast out based on current orientation and velocity (and torque) to check for objects to collide with (clamp distance)
 * 
 * On hit, stop all movement and input in player ship if a direct blow or something that is not supported by the velocity ---> triggers acceleration change --> applies damage
 *
 * The transform of this component is where the hit check will start
 *
 * There should be another component that stores recent colliding objects and recent objects that collided with it (usiing TWeakPointer), and the time that it
 * occurred in game time. When take damage, pop it off the top, and apply
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent),Blueprintable,BlueprintType)
class AIFINAL_API UAc_Predictive_Speed_Collision : public USceneComponent
{
	GENERATED_BODY()

	UPROPERTY()
	UAcDamagerList* DamageListerRef = nullptr;

protected:
	//if acceleration exceeds this number in 1 frame, then take damage
	UPROPERTY(EditDefaultsOnly,Category="SphereCast")
	float MinimumAccelerationToTakeDamage = 300;

	//Will not start raycasting before speed is this threshold, because then it's out of danger of damage
	UPROPERTY(EditDefaultsOnly,Category="SphereCast")
	float MinimumSpeedToTakeDamage = 1000;
	
	//radius of the spherecast
	UPROPERTY(EditDefaultsOnly,Category="Sphere Cast")
	float SphereCastRadius;

	
	//curve controls how far the sphere cast's end should be, depending on velocity
	//may need to multiply the sphere cast's distance once speed hits big numbers
	UPROPERTY(EditDefaultsOnly,Category="Sphere Cast")
	UCurveFloat* SphereCastVelocityDistanceMultiplierCurve;

	//what objects to hit with collision check
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sphere Cast")
	//TArray<ECollisionChannel> HitObjectTypes;
	TArray<TEnumAsByte<EObjectTypeQuery>> HitObjectTypes;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sphere Cast")
	TArray<AActor*> ActorsToIgnore;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sphere Cast")
	TEnumAsByte<EDrawDebugTrace::Type> DrawDebugType = EDrawDebugTrace::ForOneFrame;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sphere Cast")
	bool IgnoreSelf = true;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sphere Cast")
	FLinearColor TraceColor = FLinearColor::Red;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sphere Cast")
	FLinearColor TraceHitColor = FLinearColor::Green;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Sphere Cast")
	float TraceDrawTime = 5;

	//how damage will be calculated based on current float/velocity/etc...
	UPROPERTY(EditDefaultsOnly,Category="Damage")
	UCurveFloat* ForceDamageCurve;
	
	
	//The previous frame's acceleration --- begin at zero, update at end of tick, after checking to see if there were any sudden spikes
	//check for spikes at beginning of method.
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite,Category="Acceleration")
	FVector PreviousFrameAcceleration = FVector::Zero();
	//The previous frame's velocity --- begin at zero, update at end of tick, after checking to see if there were any sudden spikes
	//check for spikes at beginning of method.
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite,Category="Acceleration")
	FVector PreviousFrameVelocity = FVector::Zero();
	
public:
	// Sets default values for this component's properties
	UAc_Predictive_Speed_Collision();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//calculates damage taken for a collision
	float CalculateDamageTaken(const FHighSpeedCollision& Collision);
public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
